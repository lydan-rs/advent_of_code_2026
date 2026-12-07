#include <stdio.h>
#include "stb_ds.h"

typedef struct {
	int key;
	int value[4];
} Node;

int main(int argc, char** argv) {
	Node* map = NULL;
	int id, n1,n2, n3, n4;
	int ret;
	while ((ret = scanf("%d\t%d\t%d\t%d\t%d", &id, &n1, &n2, &n3, &n4)) != EOF) {
		// printf("ID: %d, Args Parsed: %d\n", id, ret);
		Node node = {
			.key = id,
			.value = {n1, n2, n3, n4}
		};

			
	}
	return 0;
}
