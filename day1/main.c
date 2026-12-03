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

	ID_Count l1 = {.id = -1, .count = -1};
	ID_Count l2 = {.id = -1, .count = -1};
	ID_Count l3 = {.id = -1, .count = -1};

	ID_Count s1 = {.id = -1, .count = MAX_ID*2};
	ID_Count s2 = {.id = -1, .count = MAX_ID*2};
	ID_Count s3 = {.id = -1, .count = MAX_ID*2};
	
	for (int i=0; i<MAX_ID; i++) {
		ID_Count cur = {.id = i, .count = buckets[i]};
		if ( cur.count > l1.count) {
			l3 = l2;
			l2 = l1;
			l1 = cur;
		} else if ( cur.count > l2.count) {
			l3 = l2;
			l2 = cur;
		} else if (cur.count > l3.count) {
			l3 = cur;
		}
		
		if (cur.count > 0) {
			if ( cur.count < s1.count) {
				s3 = s2;
				s2 = s1;
				s1 = cur;
			} else if ( cur.count < s2.count) {
				s3 = s2;
				s2 = cur;
			} else if (cur.count < s3.count) {
				s3 = cur;
			}
		}
	}

	int l_ids_mult = l1.id * l2.id * l3.id;
	int s_ids_mult = s1.id * s2.id * s3.id;

	printf("Largest IDs Mult: %d\n", l_ids_mult);
	printf("Smallest IDs Mult: %d\n", s_ids_mult);
	

cleanup:
	if (file != NULL){
		fclose(file);
	}

	return 0;
}
