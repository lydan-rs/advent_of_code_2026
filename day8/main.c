#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

const char* seed = "qwdbpkgr";
const size_t pw_start = 1614;
const size_t lpw_start = 1000000000000001614;
const size_t pw_length = 16;
const size_t buf_cap = 1770; // Computed by hand. Absolute minimum is start+length+1 = 1631. 
const size_t tri_num = 57;
// For simplicity, allow enough space for full runs to finish.
// Pattern describes nth triangular number. So allow enough space
// 57 iterations and round up.

size_t tri_number_of(size_t value) {
	size_t r2 = 1 + (8*value);
	long double r = sqrtl((long double)r2);
	long double n = (r-1)/2;
	return (size_t)ceill(n);
}

size_t nth_tri_number(size_t n) {
	return ((n*n)+n)/2;
}

void naive_solution() {
	printf("Part 1 Solution\n");
	char* buf = malloc(buf_cap);
	printf("Buf ptr %p\n", buf);

	strcpy(buf, seed);
	int buf_len = strlen(seed);
	// fprintf(stderr, "%ld\n", strlen(buf));
	

	for (int n=0; n<tri_num; n++) {
		printf("Run %d, Copy Start: %d, \
Append Start: %d, Difference: %d\n",  
				n, 2*n, buf_len, buf_len-(2*n));
		for (int i=2*n; i>=n; i--) {
			buf[buf_len] = buf[i];
			buf_len += 1;
		}
	} 


	char* output = malloc(pw_length+1);
	strncpy(output, buf+pw_start-1, pw_length);
	output[pw_length] = 0;
	printf(">> %s\n\n", output);
	free(output);
	free(buf);
}


int main(int argc, char** argv) {
	naive_solution();
	// size_t n1630 = tri_number_of(1630);
	// printf("Tri number of 1630: %ld\n", n1630);
	// size_t tn57 = nth_tri_number(n1630);
	// printf("%ld tri number: %ld\n", n1630, tn57);
	//
	// size_t nlpw_start = tri_number_of(lpw_start);
	// size_t tn_nlpw = nth_tri_number(nlpw_start);
	// printf("Tri number of long password start: %ld\n", nlpw_start);
	// printf("%ld tri number: %ld\n", nlpw_start, tn_nlpw);
	//
	//
	//
	printf("Tri number of 1283: %ld\n", tri_number_of(1283));
	

	return 0;
}
