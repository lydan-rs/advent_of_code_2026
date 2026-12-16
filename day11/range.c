#include "range.h"
#include "instruction.h"
#include <assert.h>
#include <stdbool.h>
#include <stdio.h>

long int lmax(long int a, long int b) {
	if (a > b) {
		return a;
	}
	return b;
}

long int lmin(long int a, long int b) {
	if (a < b) {
		return a;
	}
	return b;
}

RangeList init_range_list(long int starting_value) {
	RangeList r = {
		.data = NULL,
		.n_ranges = 1,
		.n_unique_values = 1,
	};

	RangeNode n = {
		.lower = starting_value,
		.upper = starting_value,
	};

	arrput(r.data, n);
	
	return r;
}

void range_list_free(RangeList* list) {
	arrfree(list->data);
	list->data = NULL;
	list->n_ranges = 0;
	list->n_unique_values = 0;
	list = NULL;
}

RangeNode* range_at(RangeList* list, int i) {
	return &(list->data[i]);
}

void inverse_AD(RangeNode* n, long int value) {
		long int l = n->lower - value;
		long int u = n->upper - value;
		n->lower = lmin(l,u);
		n->upper = lmax(l,u);
}

void inverse_AD_all(RangeList* list, long int value) {
	for (int i=0; i<arrlen(list->data); i++) {
		RangeNode* n = range_at(list, i);
		inverse_AD(n, value);
	}
}

void inverse_MI(RangeNode* n, long int value) {
		long int l = value - n->lower;
		long int u = value - n->upper;
		n->lower = lmin(l,u);
		n->upper = lmax(l,u);
}

void inverse_MI_all(RangeList* list, long int value) {
	for (int i=0; i<arrlen(list->data); i++) {
		RangeNode* n = range_at(list, i);
		inverse_MI(n, value);
	}
}

void range_inverse_instruction(RangeNode* n, Instruction* instruction) {
		if (instruction->change_op == AD) {
			inverse_AD(n, instruction->change_value);
			return;
		} else {
			inverse_MI(n, instruction->change_value);
			return;
		}
}


int range_cmp(const void* a, const void* b) {
	const RangeNode n1 = *(const RangeNode*)a;
	const RangeNode n2 = *(const RangeNode*)b;

	if (n1.lower < n2.lower) { return -1; }
	if (n1.lower > n2.lower) { return 1; }
	return 0;
}

void sort_and_merge_overlaps(RangeList* list) {
	qsort(list->data, arrlen(list->data), sizeof(RangeNode), range_cmp);

	int i = 0;
	while (i+1 < arrlen(list->data)) {
		RangeNode* current = &(list->data[i]);
		RangeNode* next = &(list->data[i+1]);
		// printf("Len = %ld\n", arrlen(list->data));
		// printf("Test = %ld\n", current->lower);
		// printf("Test2 = %ld\n", next->lower);
		if ((next->lower-1) <= (current->upper)) {
			current->lower = lmin(current->lower, next->lower);
			current->upper = lmax(current->upper, next->upper);
			arrdel(list->data, i+1);
		} else {
			i += 1;
		}
	}
}




void range_list_handle_instruction_inverse(RangeList* list, Instruction* instruction) {
	COMP_OPS compare_op = instruction->compare_op;
	long int compare_value = instruction->compare_value;
	CHANGE_OPS change_op = instruction->change_op;
	long int change_value = instruction->change_value;

	if (compare_op == NONE) {
		if (change_op == AD) {
			// printf("AD\n");
			inverse_AD_all(list, change_value);
		} else {
			// printf("MI\n");
			inverse_MI_all(list, change_value);
		}
	}

	if (compare_op == GT) {
		long int cutoff = compare_value+1;
		int len = arrlen(list->data);
		RangeNode* new_data = NULL;

		for (int i=0; i<len; i++) {

		  RangeNode* n = range_at(list, i);
			


			/*
			 * Perfom inverse operation. If any part of the resulting range
			 * satisfies the instruction conditiion, then that portion of the
			 * transformed range will be contain valid input. We therefore 
			 * clamp the range to be within the condition, and add it to our list.
			 */
			RangeNode split = *n;

			range_inverse_instruction(&split, instruction);
			
			// If upper is less than cutoff, then no portion of the range is valid and we skip adding it,
			if (split.upper >= cutoff) { 
				split.lower = lmax(split.lower, cutoff);
				split.upper = lmax(split.upper, cutoff);
				
				// printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
				// 		n->lower, n->upper, split.lower, split.upper);
				arrput(new_data, split);
			}

			/*
			 * For ranges where the condition is not satisfied, no transformation is done.
			 * Therefore, for the original untransformed range to be a valid input, it must
			 * satisfy the condition as is. To test this, clamp upper to cutoff-1 (which is
			 * just the compare_value). If upper is less than lower after clamping, it means
			 * no part of the original range satisfied the condition, and must be discarded.
			 * Otherwise we add the clamped range to our list.
			 */
			n->upper = lmin(n->upper, compare_value);
			if (n->lower <= n->upper) {
				arrput(new_data, *n);
			}

		}
		arrfree(list->data);
		list->data = new_data;
	}

	if (compare_op == LT) {
		long int cutoff = compare_value-1;
		int len = arrlen(list->data);
		RangeNode* new_data = NULL;
		
		for (int i=0; i<len; i++) {
		  RangeNode* n = range_at(list, i);

			/*
			 * Mirrors the GT path, except this time validity is tested on the lower side.
			 */
			RangeNode split = *n;
			range_inverse_instruction(&split, instruction);

			if (split.lower <= cutoff) {
				split.lower = lmin(split.lower, cutoff);
				split.upper = lmin(split.upper, cutoff);

				// printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
				// 		n->lower, n->upper, split.lower, split.upper);
				arrput(new_data, split);
			}

			/*
			 * Again, mirrors the GT path, with validity tested on the lower side.
			 */
			n->lower = lmax(n->lower, compare_value);
			if (n->lower <= n->upper) {
				arrput(new_data, *n);
			}
		}

		arrfree(list->data);
		list->data = new_data;
	}
	
	sort_and_merge_overlaps(list);

	list->n_ranges = 0;
	list->n_unique_values = 0;
	for (int i=0; i<arrlen(list->data); i++) {
		RangeNode n = list->data[i];
		list->n_ranges += 1;
		list->n_unique_values += (n.upper - n.lower + 1);
	}
}

