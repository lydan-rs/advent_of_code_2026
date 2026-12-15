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
	int previous;
  int next;
} RangeNode;

typedef struct {
	RangeNode* data;
	int* gaps;
	int head;
	int tail;
} RangeList;


RangeList init_range_list(long int starting_value);
void range_list_handle_instruction_inverse(RangeList* list, Instruction* instruction);
RangeNode* get_next(RangeList* list, RangeNode* node);
RangeNode* get_previous(RangeList* list, RangeNode* node);
RangeNode* get_head(RangeList* list);
RangeNode* get_tail(RangeList* list);

#endif // RANGE_H
