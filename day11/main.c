#include <assert.h>
#include <stdio.h>
#include <stdbool.h>
#include "stb_ds.h"

typedef enum {
	LT,
	GT,
	AD,
	MI,
} INSTRUCTIONS;

typedef struct {
	long int value;
	INSTRUCTIONS type;
} Instruction;

typedef struct {
	long int lower;
	long int upper;
} Range;

Range reverse_AD(Range range, long int value) {
	Range r = {
		.lower = range.lower - value,
		.upper = range.upper - value,
	};
	return r;
}

Range reverse_MI(Range range, long int value) {
	Range r = {
		.lower = value - range.lower,
		.upper = value - range.upper,
	};
	return r;
}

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


Instruction* read_instruction_list(const char* filename) {
	long int value;
	char buf[32];
	Instruction* list = NULL;
	FILE* file = fopen(filename, "r");

	while (fscanf(file, "%s %ld", buf, &value) != EOF) {
		Instruction ins = {
			.value = value,
		};

		if (strcmp(buf, "MI") == 0) {
			// printf("MI\n");
			ins.type = MI;
		} else if (strcmp(buf, "AD") == 0) {
			// printf("AD\n");
			ins.type = AD;
		} else if (strcmp(buf, "GT") == 0) {
			// printf("GT\n");
			ins.type = GT;
		} else if (strcmp(buf , "LT") == 0) {
			// printf("LT\n");
			ins.type = LT;
		}

		arrput(list, ins);
	}
	fclose(file);
	return list;
}

long int execute_list(Instruction* list, long int start_acc) {
	long int acc = start_acc;
	int i = 0;
	while (i < arrlen(list)) {
		Instruction ins = list[i];
		// printf("%d %ld\n", ins.type, ins.value);
		switch (ins.type) {
			case AD:
				acc = handle_AD(acc, ins.value);
				i += 1;
				break;
			case MI:
				acc = handle_MI(acc, ins.value);
				i += 1;
				break;
			case GT:
				if (handle_GT(acc, ins.value)) {
					i += 1;
				} else {
					i += 2;
				}
				break;
			case LT:
				if (handle_LT(acc, ins.value)) {
					i += 1;
				} else {
					i += 2;
				}
				break;
		}
	}

	return acc;
}

void reverse_evaluation(Instruction* list, long int final_acc) {
	assert(arrlen(list) > 2);
	int i = arrlen(list);
	Range r = {
		.lower = final_acc,
		.upper = final_acc,
	};

	while (i > 0) {
		i -= 2;
		if (i < 0) { i = 0; }
		Instruction ins = list[i];
	}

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
	return 0;
}
