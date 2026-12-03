#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

const int MAX_ID = 999;

typedef struct {
	int id;
	int count;
} ID_Count;

int main(int argc, char *argv[])
{
	/*
	 * Open file.
	 * Read ids into buckets.
	 * Build heap.
	 * Pop top three.
	 * Multiply.
	 */

	int buckets[MAX_ID];
	for (int i=0; i<MAX_ID; i++) {
		buckets[i] = 0;
	}

	FILE *file = fopen("day1_input.txt", "r");
	if (file == NULL){
		perror("Error opening file.");
		goto cleanup;
	}
	
	char line_buf[16];
	int line_len = 0;
	char c;
	while ((c = fgetc(file)) != EOF) {
		if (isdigit(c)){
			line_buf[line_len] = c;
			line_len += 1;
		} else {
			line_buf[line_len] = 0;
			int num = atoi(line_buf);
			buckets[num] += 1;
			line_len = 0;
		}
	}

	ID_Count monte  = {.id = -1, .count = -1};
	ID_Count poppy  = {.id = -1, .count = -1};
	ID_Count bonnie = {.id = -1, .count = -1};

	for (int i=0; i<MAX_ID; i++) {
		ID_Count cur = {.id = i, .count = buckets[i]};
		if ( cur.count > monte.count) {
			bonnie = poppy;
			poppy = monte;
			monte = cur;
		} else if ( cur.count > poppy.count) {
			bonnie = poppy;
			poppy = cur;
		} else if (cur.count > bonnie.count) {
			bonnie = cur;
		}
	}

	int id_mult = monte.id * poppy.id * bonnie.id;

	printf("ID Mult: %d\n", id_mult);
	

cleanup:
	if (file != NULL){
		fclose(file);
	}

	return 0;
}
