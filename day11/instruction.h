#ifndef INSTRUCTION_H
#define INSTRUCTION_H

typedef enum {
	AD,
	MI,
} CHANGE_OPS;

typedef enum {
	NONE,
	LT,
	GT,
} COMP_OPS;

typedef struct {
	long int change_value;
	long int compare_value;
	CHANGE_OPS change_op;
	COMP_OPS compare_op;
} Instruction;

Instruction* read_instruction_list(const char* filename);

#endif // INSTRUCTION_H
