#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>


// Actual
#define SEED "qwdbpkgr"
#define PW_START 1614
#define LONG_PW_START 100000000001614
                   // 100000000000000
#define PW_LENGTH 16
// Test
// #define SEED "abcde"
// #define PW_START 60
// #define LONG_PW_START 100000000000060
// 									 // 100000000000000
//                    // 100000000000060
// #define PW_LENGTH 8

#define SHORT_PW_BUF_CAP 1770 // Computed by hand
#define SHORT_PW_TRI_NUM 57 // Computed by hand
// ^^ These were before I had the triangle number functions.

size_t tri_number_of(size_t value) {
	size_t r2 = 1 + (8*value);
	long double r = sqrtl((long double)r2);
	long double n = (r-1)/2;
	return (size_t)ceill(n);
}

double dtri_number_of(size_t value) {
	size_t r2 = 1 + (8*value);
	long double r = sqrtl((long double)r2);
	long double n = (r-1)/2;
	return n;
}

size_t nth_tri_number(size_t n) {
	return ((n*n)+n)/2;
}

void naive_solution() {
	char buf[SHORT_PW_BUF_CAP];

	strcpy(buf, SEED);
	int buf_len = strlen(SEED);

	for (int n=0; n<SHORT_PW_TRI_NUM; n++) {
		// printf("Run %d, Copy Start: %d, \
Append Start: %d, Append Start adjusted: %d\n",  
				// n, 2*n, buf_len, buf_len-8);
		for (int i=2*n; i>=n; i--) {
			buf[buf_len] = buf[i];
			buf_len += 1;
		}
	} 

	char password[PW_LENGTH+1];
	password[PW_LENGTH] = 0;
	strncpy(password, buf+PW_START-1, PW_LENGTH);
	printf("%s", password);
}

char work_back_char(const char* seed, size_t index) {
	size_t l = strlen(seed);
	while (index >= l) {
		// printf("Start Index: %ld\n", index);
		// size_t n = tri_number_of(index-8)-1;
		size_t n = (size_t)floorl(dtri_number_of(index-l));
		size_t r = nth_tri_number(n)+l;
		size_t o = index - r;
		size_t b = 2*n;
		index = b-o;
		// printf("n: %ld, r: %ld, o: %ld, b: %ld\n", n, r, o, b);
		// printf("End Index: %ld\n", index);
	}
	return seed[index];
}

void work_back_solution(size_t start) {
	char password[PW_LENGTH+1];
	password[PW_LENGTH] = 0;

	int index = 0;
	for (size_t i = 0; i<+PW_LENGTH; i++ ) {
		char c = work_back_char(SEED, i+start);
		password[i] = c;
	}
	printf("%s", password);
}


int main(int argc, char** argv) {
	printf("Part 1 Solution\n");
	printf("> Naive\n>> ");
	naive_solution();
	printf("\n> Work Back\n>> ");
	work_back_solution(PW_START-1);
	printf("\n\n");
	

	printf("Part 2 Solution\n");
	printf("> Work Back\n>> ");
	work_back_solution(LONG_PW_START-1);
	printf("\n\n");

	return 0;
}
