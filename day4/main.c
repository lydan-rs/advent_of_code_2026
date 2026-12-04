#include <stdio.h>
#include <string.h>


#define UNKNOWN '?'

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
	printf("Length of %s: %d\n", str, slen);

	int seen_chars[256];
	for (int i=0; i<256; i++) { seen_chars[i] = 0; }
	for (int i=0; i<slen; i++) { seen_chars[str[i]] += 1; }
	seen_chars['?'] = 0;

	int min_seq = 0;
	for (int i=0; i<256; i++) { if (seen_chars[i] > 0) { min_seq += 1; } }
	printf("Min sequence %d\n", min_seq);
	if (min_seq == 0) { return 1; };


	int valid_len = 0;

	for (int l=min_seq; l<=slen; l++) {
		valid_len = l;
		for (int i=0; i<slen; i++) {
			char c1 = str[ i ];
			char c2 = str[ i % l ];

			if (
					   c1 != UNKNOWN
					&& c2 != UNKNOWN
					&& c1 != c2
					) { valid_len = 0; }

		}
		if (valid_len > 0) {
			break;
		}
	}

	return valid_len;
}

int main(int argc, char** argv) {
	int seq_len = 0;
	seq_len = smallest_sequence("rgbrgbrgbr");
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("?rv");
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("o??v???y");
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("??bg?v??");
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("??b?????");
	printf("%d\n", seq_len);
	seq_len = smallest_sequence("???");
	printf("%d\n", seq_len);

	return 0;
}
