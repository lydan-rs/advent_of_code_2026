#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const char TREE = '#';
const char GROUND = '.';

typedef struct {
	char **lines;
	size_t lines_cap;
	size_t width;
	size_t height;
} Map;

Map load_map(char *filename) {
	char tmp_buf[1024];
	FILE *file = fopen(filename, "r");
	assert(file != NULL);

	Map map = {
		.lines_cap = 512,
		.lines = malloc(sizeof(char*)*512),
		.width = 0,
		.height = 0,
	};


	while (fgets(tmp_buf, 1024, file) != NULL) {
		size_t line_len = strlen(tmp_buf);
		tmp_buf[line_len-1] = 0; // Get rid of newline.
		line_len -= 1;
		char* line = malloc(line_len + 1);
		strcpy(line, tmp_buf);

		if (map.height == map.lines_cap) {
			map.lines = realloc(map.lines, map.lines_cap*2);
			map.lines_cap *= 2;
		}

		map.lines[map.height] = line;
		map.height +=1;
		// printf("%zu | %s\n", strlen(tmp_buf), tmp_buf);
	}
	map.width = strlen(map.lines[0]);

	fclose(file);
	return map;
}



void free_map(Map *map) {
	for (int i=0; i<map->height; i++) {
		free(map->lines[i]);
	}
	free(map->lines);
	map->lines_cap = 0;
	map->width = 0;
	map->height = 0;
	
}

int imin(int a, int b) {
	if (a<b) {
		return a;
	}
	return b;
}

int imax(int a, int b) {
	if (a>b) {
		return a;
	}
	return b;
}

void grid_count(char* filename, char* expected) {
	Map map =	load_map(filename);
	printf("Map dimmensions: %zu x %zu\n", map.width, map.height);
	int square_count = 0;
	int lesser_dim = imin(map.width, map.height);
	int greater_dim = imax(map.width, map.height);

	// Naive Way
	for (int x1=0; x1<map.width-1; x1++) {
		for (int y1=0; y1<map.height-1; y1++) {

			int max_edge = imin(map.width-x1-1, map.height-y1-1);
			for (int j=1; j<=max_edge; j++) {
				if (
						map.lines[x1][y1] == TREE 
						&& map.lines[x1+j][y1] == TREE 
						&& map.lines[x1][y1+j] == TREE 
						&& map.lines[x1+j][y1+j] == TREE 
					 ) {
					square_count += 1;
				}
			}

		}
	}

	printf("Square count:\n");
	printf("\tExpected: %s\n", expected);
	printf("\tCounted: %d\n", square_count);
	printf("\n");
}

int main(int argc, char *argv[])
{
	grid_count("./tests/g1_01.txt", "1");
	grid_count("./tests/g1_02.txt", "1");
	grid_count("./tests/g1_03.txt", "1");
	grid_count("./tests/g1_04.txt", "1");
	grid_count("./tests/g2_01.txt", "2");
	grid_count("./tests/g2_02.txt", "2");
	grid_count("./tests/g2_03.txt", "2");
	grid_count("./tests/g2_04.txt", "2");
	grid_count("./tests/g5_01.txt", "5");
	grid_count("./tests/g30_01.txt", "30");
	grid_count("day3_input.txt", "unknown");
	return 0;
}
