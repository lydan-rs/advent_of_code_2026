#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char* seed = "qwdbpkgr";
const size_t pw_start = 1614;
const size_t pw_length = 16;
const size_t buf_cap = 1770; // Computed by hand. Absolute minimum is start+length+1 = 1631. 
const size_t tri_num = 57;
// For simplicity, allow enough space for full runs to finish.
// Pattern describes nth triangular number. So allow enough space
// 57 iterations and round up.

int main(int argc, char** argv) {
	char* buf = malloc(buf_cap);

	strcpy(buf, seed);
	int buf_len = strlen(buf);
	fprintf(stderr, "%ld\n", strlen(buf));
	

	for (int n=0; n<tri_num; n++) {
		for (int i=2*n; i>=n; i--) {
			buf[buf_len] = buf[i];
			buf_len += 1;
		}
	} 


	char* output = malloc(pw_length+1);
	strncpy(output, buf+pw_start-1, pw_length);
	output[pw_length] = 0;
	printf("%s\n", output);
	printf("Hello There!\n");


	return 0;
}
