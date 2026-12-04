#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


#define UNKNOWN '?'

int is_l_valid(char* str, int l) {
	assert(str != NULL);
	assert(l > 0);


	int is_valid = 0;
	/*
	 * Check each index against it's modulus.
	 * If both are unknown, move on.
	 * If one is unknown, and the other isn't, set the unkown equal to the known.
	 * If both are known, and ARE NOT equal to eachother, then the
	 * sequence cannot be of length l.
	 */	
	int slen = strlen(str);
	char *working_string = malloc(slen+1);
	strcpy(working_string, str);
	is_valid = l;
	for (int i=0; i<slen; i++) {
		char c1 = working_string[ i ];
		char c2 = working_string[ i % l ];
		// printf("%c | %d, %c | %d\n", c1, i, c2, i%l);
		if (c2 == UNKNOWN && c1 != UNKNOWN) {
			working_string[ i % l ] = c1;
			c2 = c1;
		} else if (c1 == UNKNOWN && c2 != UNKNOWN) {
			working_string[ i ] = c2;
			c1 = c2;
		}

		// printf("%s\n\n", string);
		if (
					 c1 != UNKNOWN
				&& c2 != UNKNOWN
				&& c1 != c2
				) { 
			return 0; 
		}

	}

	return is_valid;
}

/*
 * Sequence is at least as long as the number of unique known colors.
 * Sequence is no longer than the length of the damaged code.
 * If a code has a repeating sequence length of l, then 
 * char[ i ] == char[ mod(i, l) ] for all indicies i in the string.
 * (We can ignore the result if either char is unknown).
 * With a greedy approach, the shortest sequence will be the first
 * value of l for which the above equality holds.
 */
int smallest_sequence(char* str) {
	int slen = strlen(str);
	// printf("Length of %s: %d\n", str, slen);

	int seen_chars[256];
	for (int i=0; i<256; i++) { seen_chars[i] = 0; }
	for (int i=0; i<slen; i++) { seen_chars[str[i]] += 1; }
	seen_chars['?'] = 0;

	int min_seq = 0;
	for (int i=0; i<256; i++) { if (seen_chars[i] > 0) { min_seq += 1; } }
	// printf("Min sequence %d\n", min_seq);
	if (min_seq == 0) { return 1; };

	for (int l=min_seq; l<=slen; l++) {
		int is_valid = is_l_valid(str, l);
		if (is_valid > 0) { return l; }
	}
	return 0;
}

int main(int argc, char** argv) {
	int total_cost = 0;
	int seq_len = 0;

	// seq_len = smallest_sequence("?????ggb"); // gbggbggb
	// printf("%d\n", seq_len);

	seq_len = smallest_sequence("rgbrgbrgbr");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("?rv");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("o??v???y");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("??bg?v??");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("??b?????");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("???");
	total_cost += seq_len;
	printf("%d\n", seq_len);
	printf("Test Cost: %d\n", total_cost);


	FILE *file = fopen("day4_input.txt", "r");
	assert(file != NULL);

	total_cost = 0;

	char buffer[1024];
	while (fgets(buffer, 1024, file) != NULL) {
		size_t line_len = strlen(buffer);
		buffer[line_len-1] = 0; // Get rid of newline.
		line_len -= 1;
		int cost = smallest_sequence(buffer);	
		// printf("%d | %s\n", cost, buffer);
		total_cost += cost;
	}
	printf("Total Cost: %d\n", total_cost);

	rewind(file);

	size_t code_cap = 256;
	char* full_code = calloc(sizeof(char), code_cap);

	while (fgets(buffer, 1024, file) != NULL) {
		size_t line_len = strlen(buffer);
		// What happens if a line is too big for the buffer? Is the last character still a null terminator?
		if (buffer[line_len-1] == '\n') { 
			buffer[line_len-1] = 0; 
			line_len -= 1;
		} // Get rid of newline.

		while (1==1) {
			if (strlen(full_code) + line_len + 1 > code_cap) {
				code_cap *= 2;
				full_code = realloc( full_code, code_cap );
			} else {
				break;
			}
		}

		strcat(full_code, buffer);
	}

	int cost = smallest_sequence(full_code);	
	printf("Full code cost: %d\n", cost);

	fclose(file);




	return 0;
}
