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


typedef struct {
	char* key;
	char** value;
} Node;

Node node_init(char* key) {
	char* copy = malloc(strlen(key)+1);
	strcpy(copy, key);
	Node node = {
		.key = copy,
		.value = NULL
	};
	return node;
}

// TODO: Figure out why freeing node key gives free(): invalid pointer error.
void node_free(Node* node){
	if (node == NULL) { return; }
	if (node->key != NULL) {
		//fprintf(stderr, "Key: %s\n", node->key);
		//fprintf(stderr, "Freeing Key mem\n");
		free(node->key);
		node->key = NULL;
	}
	if (node->value != NULL) {
		//fprintf(stderr, "Freeing values mem\n");
		for (int v=0; v<arrlen(node->value); v++) {
      char* ptr = node->value[v];
			if (ptr!=NULL) {
				free(ptr);
				node->value[v] = NULL;
			}
		}
		//fprintf(stderr, "Freeing values holder mem\n");
		arrfree(node->value);
		node->value = NULL;
	}
}

void node_map_free(Node* map) {
	// //fprintf(stderr, "Freeing nodes\n");
	// for (int n=0; n<shlen(map); n++) {
	// 	Node node = map[n];
	// 	node_free(&node);
	// }	
	//fprintf(stderr, "Freeing map memory\n");
	shfree(map);
}


void recurse(char* in_string, Instruction *instructions, Node** map, size_t level) {
	int total = 0;
	//fprintf(stderr, "------------\n");
	//fprintf(stderr, "recurse: level %ld.\n", level);
	//fprintf(stderr, "%s\n", in_string);
	if (level==0) { return; }

	Node *node = NULL;

	if (*map != NULL) {
		node = shgetp_null(*map, in_string);
	}

	if (node == NULL) {
		//fprintf(stderr, "recurse: building children.\n");
		char** children = NULL;
		for (int i=0; i<arrlen(instructions); i++) {
			char *child = process_instruction(in_string, instructions[i]);
			arrput(children, child);
			//fprintf(stderr, "%s\n", child);
		}

		//fprintf(stderr, "\n");
		//fprintf(stderr, "recurse: insert new node into map.\n");
		//fprintf(stderr, "recures map ptr: %p\n", *map);
		shput(*map, in_string, children);
		node = shgetp_null(*map, in_string);
	}

	char** children = node->value;

	//fprintf(stderr, "recurse: recurse children.\n");
	//fprintf(stderr, "------------\n");
	for (int i=0; i<arrlen(children); i++) {
		char* child_key = children[i];
		
		recurse(child_key, instructions, map, level-1);

		/*
		 * NOTE: The problem I'm getting with under counting is that
		 * a key having been seen and inserted into the map IS NOT 
		 * the same as its subtree being explored to an appropriate depth.
		 * Say we see a key at level 1. That key will be inserted into the map,
		 * but its children won't be explored. So when we see it again at a higher
		 * level the incorrect assumption is made that we've explore below it.
		 * This is causing the undercounting.
		 * The solution is to either switch to a proper DFS setup, or
		 * memoize the highest depth it was seen at. Both of those require extra
		 * work and right now exploring the whole tree is fine so I'm going to 
		 * leave it at the semi-naive method.
		 */
		// Node *child = shgetp_null(*map, child_key);
		// if (child==NULL) {
		// 	total += recurse(child_key, instructions, map, level-1);
		// }
	}
}

void test_example_instructions() {
	//fprintf(stderr, "Initialising Instructions\n");
	Instruction *instructions = NULL;
	Instruction i1 = {.lhs='9', .type=APPEND};
	arrput(instructions, i1);
	Instruction i2 = {.lhs='9', .type=MULT};
	arrput(instructions, i2);
	Instruction i3 = {.lhs='2', .type=DIV};
	arrput(instructions, i3);
	Instruction i4 = {.lhs='1', .rhs='9', .type=SWAP};
	arrput(instructions, i4);
	Instruction i5 = {.type=OCT};
	arrput(instructions, i5);
	Instruction i6 = {.type=BKSP};
	arrput(instructions, i6);
	

	//fprintf(stderr, "Initialising Map\n");
	Node *map = NULL;
	//fprintf(stderr, "Begining Recursion\n");
	recurse("0", instructions, &map, 4);

	int sum = 0;
	//fprintf(stderr, "Printing Keys\n");
	for (int i=0; i<shlen(map); i++) {
		Node node = map[i];
		//fprintf(stderr, "%s\n", node.key);
		sum += atoi(node.key);
	}
	//fprintf(stderr, "Sum = %d\n", sum);


	//fprintf(stderr, "Freeing map\n");
	node_map_free(map);
	map = NULL;

}

void part1_solution() {
	//fprintf(stderr, "Initialising Instructions\n");
	Instruction *instructions = NULL;
	Instruction i1 = {.lhs='8', .type=MULT};
	arrput(instructions, i1);

	Instruction i2 = {.lhs='8', .type=APPEND};
	arrput(instructions, i2);

	Instruction i3 = {.type=OCT};
	arrput(instructions, i3);

	Instruction i4 = {.lhs='2', .type=DIV};
	arrput(instructions, i4);

	Instruction i5 = {.lhs='9', .type=MULT};
	arrput(instructions, i5);

	Instruction i6 = {.lhs='1', .rhs='9', .type=SWAP};
	arrput(instructions, i6);

	Instruction i7 = {.lhs='0', .rhs='9', .type=SWAP};
	arrput(instructions, i7);

	Instruction i8 = {.type=BKSP};
	arrput(instructions, i8);

	Instruction i9 = {.lhs='2', .type=APPEND};
	arrput(instructions, i9);

	//fprintf(stderr, "Initialising Map\n");
	Node *map = NULL;
	sh_new_strdup(map);
	//fprintf(stderr, "Begining Recursion\n");
	recurse("0", instructions, &map, 4);

	int sum = 0;
	//fprintf(stderr, "Printing Keys\n");
	for (int i=0; i<shlen(map); i++) {
		Node node = map[i];
		//fprintf(stderr, "%s\n", node.key);
		sum += atoi(node.key);
	}
	//fprintf(stderr, "Sum = %d\n", sum);

	//fprintf(stderr, "Freeing map\n");
	node_map_free(map);
	map = NULL;

}

void part2_solution() {
	Instruction *instructions = NULL;
	Instruction i1 = {.lhs='8', .type=MULT};
	arrput(instructions, i1);

	Instruction i2 = {.lhs='8', .type=APPEND};
	arrput(instructions, i2);

	Instruction i3 = {.type=OCT};
	arrput(instructions, i3);

	Instruction i4 = {.lhs='2', .type=DIV};
	arrput(instructions, i4);

	Instruction i5 = {.lhs='9', .type=MULT};
	arrput(instructions, i5);

	Instruction i6 = {.lhs='1', .rhs='9', .type=SWAP};
	arrput(instructions, i6);

	Instruction i7 = {.lhs='0', .rhs='9', .type=SWAP};
	arrput(instructions, i7);

	Instruction i8 = {.type=BKSP};
	arrput(instructions, i8);

	Instruction i9 = {.lhs='2', .type=APPEND};
	arrput(instructions, i9);

	Node *map = NULL;
	sh_new_strdup(map);
	char** stack;
	arrput(stack, "0");

	while (arrlen(stack) > 0) {
		char* key = arrpop(stack);	
		if ( shgetp_null(map, key) != NULL ) {
			continue;
		}

		char** children = NULL;
		for (int i=0; i<arrlen(instructions); i++) {
			char *child = process_instruction(key, instructions[i]);
			arrput(children, child);
			if( strlen(child)<=4 && shgetp_null(map, child)==NULL ) {
				arrput(stack, child);
			}
		}

		shput(map, key, children);
	}

	int sum = 0;
	for (int i=0; i<shlen(map); i++) {
		Node node = map[i];
		int value = atoi(node.key);
		if (value <= 9999) {
			sum += value;
		}
	}
	fprintf(stderr, "Sum = %d\n", sum);

	node_map_free(map);
	map = NULL;

}
int main(int argc, char** argv) {
	// test_instruction_functions();
	// test_example_instructions();
	// part1_solution();
	part2_solution();

	return 0;
}
