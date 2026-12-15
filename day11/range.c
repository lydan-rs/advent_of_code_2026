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
		.gaps = NULL,
		.head = HEAD_IDX,
		.tail = TAIL_IDX,
	};

	RangeNode n = {
		.lower = starting_value,
		.upper = starting_value,
		.previous = HEAD_IDX,
		.next = TAIL_IDX,
	};

	arrput(r.data, n);
	arrput(r.gaps, 0);
	arrpop(r.gaps);
	r.head = 0;
	r.tail = 0;
	
	return r;
}

RangeNode* get_previous(RangeList* list, RangeNode* node) {
	if (node->previous == HEAD_IDX) { return NULL; }
	return &(list->data[node->previous]);
}

RangeNode* get_next(RangeList* list, RangeNode* node) {
	if (node->next == TAIL_IDX) { return NULL; }
	return &(list->data[node->next]);
}

RangeNode* get_head(RangeList* list) {
	return &(list->data[list->head]);
}

RangeNode* get_tail(RangeList* list) {
	return &(list->data[list->tail]);
}

void inverse_AD(RangeNode* n, long int value) {
		n->lower = n->lower - value;
		n->upper = n->upper - value;
}

void inverse_AD_all(RangeList* list, long int value) {
	RangeNode* n = get_head(list);
	while (n != NULL) {
		inverse_AD(n, value);
		n = get_next(list, n);
	}
}

void inverse_MI(RangeNode* n, long int value) {
		n->lower = value - n->lower;
		n->upper = value - n->upper;
}

void inverse_MI_all(RangeList* list, long int value) {
	RangeNode* n = get_head(list);
	while (n != NULL) {
		inverse_MI(n, value);
		n = get_next(list, n);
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


void range_list_insert_split(RangeList* list, RangeNode n) {
	int split_node_idx;
	if (arrlen(list->gaps)) {
		split_node_idx = arrpop(list->gaps);
	} else {
		split_node_idx = arrlen(list->data);
		arrput(list->data, n);
	}

	// RangeNode* split_node = &(list->data[split_node_idx]);
	RangeNode* split_node = list->data + split_node_idx;
	RangeNode* head = get_head(list);
	RangeNode* tail = get_tail(list);

	if (split_node->upper < head->lower) {
		split_node->previous = HEAD_IDX;
		split_node->next = list->head;
		list->head = split_node_idx;
		head->previous = split_node_idx;
		head = split_node;
	} else if (split_node->lower >= tail->lower) {
		split_node->previous = list->tail;
		split_node->next = TAIL_IDX;
		tail->next = split_node_idx;
		list->tail = split_node_idx;
		tail = split_node;
	} else {
		RangeNode* other = head;
		while (split_node->lower < other->upper) {
			if (other->next == TAIL_IDX) { break; }
			other = &(list->data[other->next]);
		}

		split_node->previous = other->previous;
		split_node->next = other->next;
		RangeNode* next = &(list->data[other->next]);
		next->previous = split_node_idx; 
		other->next = split_node_idx;
	}

	// merge_with_surrounding(list, split_node);
	RangeNode* previous = get_previous(list, split_node);
	while ( previous != NULL &&
			(split_node->lower - 1) <= previous->upper) {
		
		split_node->lower = lmin(split_node->lower, previous->lower);
		split_node->upper = lmax(split_node->upper, previous->upper);

		arrput(list->gaps, split_node->previous);
		split_node->previous = previous->previous;
		RangeNode* pp = get_previous(list, previous);
		if (pp == NULL) {
			list->head = split_node_idx;
		} else {
			pp->next = split_node_idx;
		}
		previous = pp;
	}

	RangeNode* next = get_next(list, split_node);
	while ( next != NULL &&
			(split_node->lower - 1) <= next->upper) {

		printf("Hello\n");

		split_node->lower = lmin(split_node->lower, next->lower);
		split_node->upper = lmax(split_node->upper, next->upper);

		arrput(list->gaps, split_node->next);
		split_node->next = next->next;



		RangeNode* nn = get_next(list, next);
		if (nn == NULL) {
			list->tail = split_node_idx;
		} else {
			nn->previous = split_node_idx;
		}
		next = nn;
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
			return;
		} else {
			printf("MI\n");
			inverse_MI_all(list, change_value);
			return;
		}
	}

	if (compare_op == GT) {
		RangeNode* n = get_tail(list);
		while (n != NULL) {
			if (n->lower > compare_value) {
				// Invert the op.
				range_inverse_instruction(n, instruction);
				get_previous(list, n);
			} else if (!(n->upper < compare_value)) {
				// Split
				RangeNode split = {
					.lower = compare_value,
					.upper = n->upper,
				};
				n->upper = compare_value;

				// Shift
				range_inverse_instruction(&split, instruction);

				printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
						n->lower, n->upper, split.lower, split.upper);
				// Insert and Merge
				range_list_insert_split(list, split);
				return;
			} else {
				return;
			}
		}
	}

	if (compare_op == LT) {
		RangeNode* n = get_head(list);
		while (n != NULL) {
			if (n->upper < compare_value) {
				// Invert the op.
				range_inverse_instruction(n, instruction);
				n = get_next(list, n);
			} else if (!(n->lower > compare_value)) {
				// Split
				RangeNode split = {
					.lower = n->lower,
					.upper = compare_value,
				};
				n->lower = compare_value;

				// Shift
				range_inverse_instruction(&split, instruction);

				printf("Orig Lower %ld\nOrig Upper %ld\nSplit Lower %ld\nSplit Upper %ld\n",
						n->lower, n->upper, split.lower, split.upper);
				// Insert and Merge
				range_list_insert_split(list, split);
				return;
			} else {
				return;
			}
		}
	}
}

