// source range.c
#ifndef RANGE_H
#define RANGE_H

#include "stb_ds.h"
#include "instruction.h"

#define HEAD_IDX -1
#define TAIL_IDX -2

typedef struct {
	long int lower;
	long int upper;
} RangeNode;

typedef struct {
	RangeNode* data;
	long int n_ranges;
	long int n_unique_values;
} RangeList;


RangeList init_range_list(long int starting_value);
void range_list_free(RangeList* list);
void range_list_handle_instruction_inverse(RangeList* list, Instruction* instruction);

#endif // RANGE_H
