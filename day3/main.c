#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char TREE = '#';
const char GROUND = '.';

typedef struct {
	char **lines;
	size_t width;
	size_t height;
} Map;

void load_map(char *filename) {
	char* tmp_buffer = NULL;
	long filesize = 0;
	FILE *file = fopen(filename, "r");
	assert(file != NULL);

	int success = fseek(file, 0, SEEK_END);
	if (success==0) {
		filesize = ftell(file);
		assert(filesize != -1);
		printf("Filesize: %ld\n", filesize);
		tmp_buffer = malloc(filesize+10);	
		rewind(file);
		// char *str = fgets(buffer, filesize, file);	
		// assert(str != NULL);
		// printf("%s\n", str);
		while (fgets(tmp_buffer, filesize, file) != NULL) {
			size_t line_len = strlen(tmp_buffer);
			tmp_buffer[line_len-1] = 0;

			printf("%zu | %s\n", strlen(tmp_buffer), tmp_buffer);
		}
	}

	fclose(file);



}

void free_map(Map *map) {
	
}

int main(int argc, char *argv[])
{
	load_map("day3_input.txt");

	return 0;
}
