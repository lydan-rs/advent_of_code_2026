#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include "stb_ds.h"
#include "instruction.h"
#include "range.h"




long int handle_AD(long int acc, long int value) {
	return acc + value;
}

long int handle_AD_inv(long int acc, long int value) {
	return acc - value;
}

long int handle_MI(long int acc, long int value) {
	return value - acc;
}

long int handle_MI_inv(long int acc, long int value) {
	return value - acc;
}

bool handle_GT(long int acc, long int value) {
	return (acc > value);
}

bool handle_LT(long int acc, long int value) {
	return (acc < value);
}



long int execute_list(Instruction* list, long int start_acc) {
	long int acc = start_acc;
	int i = 0;
	while (i < arrlen(list)) {
		Instruction ins = list[i];

		if (ins.compare_op == GT && !handle_GT(acc, ins.compare_value)) {
			i += 1;
			continue;
		}

		if (ins.compare_op == LT && !handle_LT(acc, ins.compare_value)) {
			i += 1;
			continue;
		}

		if (ins.change_op == AD) {
			acc = handle_AD(acc, ins.change_value);
		} else {
			acc = handle_MI(acc, ins.change_value);
		}

		i += 1;
	}

	return acc;
}

void reverse_evaluation(Instruction* instruction_list, long int final_acc) {
	assert(arrlen(instruction_list) > 2);
	int i = arrlen(instruction_list)-1;
	RangeList range_list = init_range_list(final_acc);
	while (i >= 0) {
		printf("Reverse Evaluation of Instruction %d\n", i);
		range_list_handle_instruction_inverse(&range_list, &instruction_list[i]);
		i -= 1;
		RangeNode* node = get_head(&range_list);
		while (node != NULL) {
			printf("Lower: %ld, Upper: %ld\n", node->lower, node->upper);
			node = get_next(&range_list, node);
		}
		printf("\n");
	}

	long int range_count = 0;
	long int value_count = 0;

	printf("\n");
	RangeNode* node = &(range_list.data[range_list.head]);
	while (node != NULL) {
		printf("Lower: %ld, Upper: %ld\n", node->lower, node->upper);
		range_count += 1;
		value_count += (node->upper - node->lower + 1);
		node = get_next(&range_list, node);
	}

	// printf("%ld\n", arrlen(range_list.data));
	printf("Range Count: %ld, Value Count: %ld\n", range_count, value_count);
}

int main(int argc, char** argv) {
	Instruction* list = NULL;
	long int result;

	list = read_instruction_list("day11_example.day11");
	result = execute_list(list, 2026);
	printf("Example Part 1 Result: %ld\n", result);
	arrfree(list);
	list = NULL;

	list = read_instruction_list("day11_input.day11");
	result = execute_list(list, 2026);
	printf("Input Part 1 Result: %ld\n", result);
	arrfree(list);
	list = NULL;


	list = read_instruction_list("day11_example.day11");
	printf("Example Part 2 Results\n");
	reverse_evaluation(list, 2026);
	printf("\n");
	arrfree(list);
	list = NULL;



	return 0;
}
