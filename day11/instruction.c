#include "instruction.h"
#include <stdio.h>
#include <string.h>
#include "stb_ds.h"

Instruction* read_instruction_list(const char* filename) {
	long int value;
	char buf[32];
	Instruction* list = NULL;
	FILE* file = fopen(filename, "r");

	Instruction ins = {
				.change_value = 0,
				.compare_value = 0,
				.change_op = 0,
				.compare_op = NONE,
			};

	while (fscanf(file, "%s %ld", buf, &value) != EOF) {

		if (strcmp(buf, "MI") == 0) {
			ins.change_op = MI;
			ins.change_value = value;
			arrput(list, ins);
			ins = (Instruction) {
				.change_value = 0,
				.compare_value = 0,
				.change_op = 0,
				.compare_op = NONE,
			};
		} else if (strcmp(buf, "AD") == 0) {
			ins.change_op = AD;
			ins.change_value = value;
			arrput(list, ins);
			ins = (Instruction) {
				.change_value = 0,
				.compare_value = 0,
				.change_op = 0,
				.compare_op = NONE,
			};
		} else if (strcmp(buf, "GT") == 0) {
			ins.compare_op= GT;
			ins.compare_value = value;
		} else if (strcmp(buf , "LT") == 0) {
			ins.compare_op = LT;
			ins.compare_value = value;
		}

	}
	fclose(file);
	return list;
}
