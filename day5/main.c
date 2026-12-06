#include <assert.h>
#include <stdio.h>
#include "stb_ds.h"

#define BUFFER_LEN 256

typedef enum {
	MULT,
	APPEND,
	DIV,
	SWAP,
	BKSP,
	OCT,
} INSTRUCTION_SET;

typedef struct {
	char lhs;
	char rhs;
	INSTRUCTION_SET type;
} Instruction;

void smult(char* buf, size_t len, char c) {
	int value = atoi(buf);
	char tmp[2];
	sprintf(tmp, "%c", c);
	int multiplier = atoi(tmp);

	sprintf(buf, "%d", (value*multiplier));
}

void sappend(char* buf, size_t len, char c) {
	if (len==1 && buf[0]=='0') {
		buf[0] = c;
		return;
	}
	buf[len] = c;
	buf[len+1] = 0;
}

void sdiv(char* buf, size_t len, char c) {
	int value = atoi(buf);
	char tmp[2];
	sprintf(tmp, "%c", c);
	int divider = atoi(tmp);

	sprintf(buf, "%d", (value/divider));
}

void sswap(char* buf, size_t len, char f, char t) {
	for (int i=0; i<len; i++) {
		if (buf[i] == f) {
			buf[i] = t;
		}
	}
}

void sbksp(char* buf, size_t len) {
	if (len==1) {
		buf[0] = '0';
		return;
	}
	buf[len-1] = 0;
}

void soct(char* buf, size_t len) {
	int number = atoi(buf);
	sprintf(buf, "%o", number);
}

void test_instruction_functions() {
	char buf[BUFFER_LEN];
	
	strcpy(buf, "0");
	sappend(buf, strlen(buf), '3');
	printf("sappend 3 on 0. Expect 3, Got %s\n", buf);

	strcpy(buf, "3");
	sappend(buf, strlen(buf), '3');
	printf("sappend 3 on 3. Expect 33, Got %s\n", buf);

	strcpy(buf, "0");
	smult(buf, strlen(buf), '3');
	printf("smult 3 on 0. Expect 0, Got %s\n", buf);
	
	strcpy(buf, "3");
	smult(buf, strlen(buf), '3');
	printf("smult 3 on 3. Expect 9, Got %s\n", buf);
	
	sdiv(buf, strlen(buf), '2');
	printf("sdiv 2 on 9. Expect 4, Got %s\n", buf);
	
	strcpy(buf, "123454321");
	sswap(buf, strlen(buf), '2', '9');
	printf("sswap 2 for 9 on 123454321. Expect 193454391, Got %s\n", buf);

	strcpy(buf, "123");
	soct(buf, strlen(buf));
	printf("soct 3 on 123. Expect 173, Got %s\n", buf);

	strcpy(buf, "26");
	sbksp(buf, strlen(buf));
	printf("bksp on 26. Expect 2, Got %s\n", buf);

	strcpy(buf, "2");
	sbksp(buf, strlen(buf));
	printf("bksp on 2. Expect 0, Got %s\n", buf);

	strcpy(buf, "0");
	sbksp(buf, strlen(buf));
	printf("bksp on 0. Expect 0, Got %s\n", buf);
}

char* process_instruction(char* in_string, Instruction instruction) {
	char buffer[BUFFER_LEN];
	size_t str_len = strlen(in_string);
	assert(str_len < BUFFER_LEN/2);
	strcpy(buffer, in_string);

	switch (instruction.type) {
		case MULT:
			smult(buffer, str_len, instruction.lhs);
			break;
		case APPEND:
			sappend(buffer, str_len, instruction.lhs);
			break;
		case DIV:
			sdiv(buffer, str_len, instruction.lhs);
			break;
		case SWAP:
			sswap(buffer, str_len, instruction.lhs, instruction.rhs);
			break;
		case BKSP:
			sbksp(buffer, str_len);
			break;
		case OCT:
			soct(buffer, str_len);
			break;
	}	

	char* out = malloc(strlen(buffer)+1);
	strcpy(out, buffer);
	return out;
}

void recurse(char* in_string, void* map, size_t level) {

}

typedef struct {
	char* key;
	char** value;
} Node;

Node node_init(char* key) {
	Node node = {
		.key = key,
		.value = NULL
	};
	return node;
}

int main(int argc, char** argv) {
	test_instruction_functions();
	// char** child_list = NULL;
	// arrput(child_list, "Hello");
	// arrput(child_list, "there!");
	// arrput(child_list, "General");
	// arrput(child_list, "Kenobi!");
	//
	// printf("%s", child_list[0]);
	// for (int i=1; i<arrlen(child_list); i++) {
	// 	printf(" %s", child_list[i]);
	// }
	// printf("\n");
	// Node* map = NULL;
	// Node node1 = node_init("ep3");
	// node1.value = child_list;
	// shputs(map, node1);
	// Node *node = shgetp_null(map, "ep2");
	// if (node != NULL) {
	// 	printf("%s", node->value[0]);
	// 	for (int i=1; i<arrlen(node->value); i++) {
	// 		printf(" %s", node->value[i]);
	// 	}
	// 	printf("\n");
	// }	else {
	// 	printf("Not such node exists.\n");
	// }

	return 0;
}
