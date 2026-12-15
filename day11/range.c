#include "range.h"
#include "instruction.h"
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
	// qsort(list->data, arrlen(list->data), sizeof(RangeNode), range_cmp);

	int i = 0;
	while (i+1 < arrlen(list->data)) {
		RangeNode* current = &(list->data[i]);
		RangeNode* next = &(list->data[i+1]);
		// printf("Len = %ld\n", arrlen(list->data));
		// printf("Test = %ld\n", current->lower);
		// printf("Test2 = %ld\n", next->lower);
		if ((next->lower - 1) <= (current->upper)) {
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
			printf("AD\n");
			inverse_AD_all(list, change_value);
		} else {
			printf("MI\n");
			inverse_MI_all(list, change_value);
		}
	}

	if (compare_op == GT) {
		long int cutoff = compare_value+1;
		int len = arrlen(list->data);
		for (int i=0; i<len; i++) {
		  RangeNode* n = range_at(list, i);
			RangeNode split = *n;

			range_inverse_instruction(&split, instruction);

			if (split.upper < compare_value) {
				continue;
			}
			split.lower = lmax(split.lower, cutoff);
			split.upper = lmax(split.upper, cutoff);
			
			arrput(list->data, split);

			printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
					n->lower, n->upper, split.lower, split.upper);
		}
		sort_and_merge_overlaps(list);
	}

	if (compare_op == LT) {
		long int cutoff = compare_value-1;
		int len = arrlen(list->data);
		for (int i=0; i<len; i++) {
		  RangeNode* n = range_at(list, i);
			RangeNode split = *n;

			// Shift
			range_inverse_instruction(&split, instruction);

			if (split.lower > compare_value) {
				continue;
			}
			split.lower = lmin(split.lower, cutoff);
			split.upper = lmin(split.upper, cutoff);
			arrput(list->data, split);

			printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
					n->lower, n->upper, split.lower, split.upper);
		}
		sort_and_merge_overlaps(list);
	}


	list->n_ranges = 0;
	list->n_unique_values = 0;
	for (int i=0; i<arrlen(list->data); i++) {
		RangeNode n = list->data[i];
		list->n_ranges += 1;
		list->n_unique_values += (n.upper - n.lower + 1);
	}
}

