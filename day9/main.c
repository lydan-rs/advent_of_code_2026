#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define INPUT_WIDTH 140


typedef enum {
	DAMG  = 1 << 0,
	OBS   = 1 << 1,
	VERT  = 1 << 2,
	HORIZ = 1 << 3,
	RTB   = 1 << 4,
	LTB   = 1 << 5,
	RTA   = 1 << 6,
	LTA   = 1 << 7,
	ERROR = 0,
	UNKNOWN,
} TRACE_TYPE;

TRACE_TYPE char_to_trace(char c) {
	switch (c) {
		case '#':
			return OBS;
		case '.':
			return DAMG;
		case '|':
			return VERT;
		case '-':
			return HORIZ;
		case 'F':
			return RTB;
		case '7':
			return LTB;
		case 'L':
			return RTA;
		case 'J':
			return LTA;
		case 'X':
			return ERROR;
		default:
			return UNKNOWN;
	}
}

char trace_to_char(TRACE_TYPE t) {
	switch (t) {
		case OBS:
			return '#';
		case DAMG:
			return '.';
		case VERT:
			return '|';
		case HORIZ:
			return '-';
		case RTB:
			return 'F';
		case LTB:
			return '7';
		case RTA:
			return 'L';
		case LTA:
			return 'J';
		case ERROR:
			return 'X';
		default:
			return '?';
	}
}

typedef struct {
	char data[INPUT_WIDTH*INPUT_WIDTH];
	size_t width;
	size_t height;
} Grid;

char char_at(Grid* grid, int x, int y) {
	assert(x >= 0 && x < grid->width);
	assert(y >= 0 && y < grid->height);
	int index = (y*grid->width) + x;
	char c = grid->data[index];
	return c;
}

void set_at(Grid* grid, int x, int y, char c) {
	assert(x >= 0 && x < grid->width);
	assert(y >= 0 && y < grid->height);
	int index = (y*grid->width) + x;
	grid->data[index] = c;
}

void print_grid(Grid* grid) {
	for (int y=0; y<grid->height; y++) {
		char* start = grid->data + (y*grid->width);
		fwrite(start, 1, grid->width, stdout);
		fputc('\n', stdout);
	}
}

void read_grid(Grid* grid, const char* filename) {
	char buffer[INPUT_WIDTH+2];
	FILE* file = fopen(filename, "r");

	while (fgets(buffer, INPUT_WIDTH+2, file) != NULL) {
		if (grid->width == 0){
			grid->width = strlen(buffer)-1;
		} 
		int width = grid->width;
		char* memstart = grid->data + (width * grid->height);
		memcpy(memstart, buffer, width);
		grid->height += 1;
	}
}

char decide_char(char l, char r, char t, char b) {
	TRACE_TYPE left_trace = char_to_trace(l);
	TRACE_TYPE right_trace = char_to_trace(r);
	TRACE_TYPE top_trace = char_to_trace(t);
	TRACE_TYPE bot_trace = char_to_trace(b);

	TRACE_TYPE possible_traces = 255;
	possible_traces = possible_traces & ~DAMG;
	possible_traces = possible_traces & ~OBS;

	
	if (
			top_trace == ERROR
			|| top_trace == OBS
			|| top_trace == HORIZ
			|| top_trace == RTA
			|| top_trace == LTA
			) { 
		TRACE_TYPE impossible_traces = VERT|RTA|LTA;
		possible_traces = possible_traces & ~impossible_traces;
	}

	if (
			bot_trace == ERROR
			|| bot_trace == OBS
			|| bot_trace == HORIZ
			|| bot_trace == RTB
			|| bot_trace == LTB
			) { 
		TRACE_TYPE impossible_traces = VERT|RTB|LTB;
		possible_traces = possible_traces & ~impossible_traces;
	}

	if (
			left_trace == ERROR
			|| left_trace == OBS
			|| left_trace == VERT
			|| left_trace == LTA
			|| left_trace == LTB
			) { 
		TRACE_TYPE impossible_traces = HORIZ|LTB|LTA;
		possible_traces = possible_traces & ~impossible_traces;
	}

	if (
			right_trace == ERROR
			|| right_trace == OBS
			|| right_trace == VERT
			|| right_trace == RTA
			|| right_trace == RTB
			) { 
		TRACE_TYPE impossible_traces = HORIZ|RTB|RTA;
		possible_traces = possible_traces & ~impossible_traces;
	}

	if (possible_traces == ERROR) {
		return trace_to_char(ERROR);
	} else if (char_to_trace(trace_to_char(possible_traces)) == UNKNOWN) {
		return trace_to_char(DAMG);
	} else {
		return trace_to_char(possible_traces);
	}

}

bool solve_tile(Grid* grid, int x,  int y) {
	char c = char_at(grid, x, y);
	if (c != trace_to_char(DAMG)) {
		return false;
	}

	char l = trace_to_char(ERROR);
	char r = l;
	char t = l;
	char b = l;

	if (x > 0) { l = char_at(grid, x-1, y); }
	if (x < grid->width-1) { r = char_at(grid, x+1, y); }
	if (y > 0) { t = char_at(grid, x, y-1); }
	if (y < grid->height-1) { b = char_at(grid, x, y+1); }

	char result = decide_char(l, r, t, b);
	set_at(grid, x, y, result);	
	if (result == c) {
		return false;
	}
	return true;
}

int main(int argc, char** argv) {
	printf("%ld\n", sizeof(TRACE_TYPE));	
	printf("%d\n", DAMG);	
	printf("%d\n", DAMG|OBS);	
	printf("%d\n", DAMG|OBS|VERT);	
	TRACE_TYPE t = 255;
	printf("%d\n", t);	
	printf("%d\n", t & ~LTA);	

	Grid grid  = {.width = 0, .height = 0};
	read_grid(&grid, "example1.txt");
	print_grid(&grid);
	printf("\n");

	int num_changed = 1;
	while (num_changed > 0){
		printf("Solving...\n");
		num_changed = 0;	
		for (int y=0; y<grid.height; y++) {
			for (int x=0; x<grid.width; x++) {
				if (solve_tile(&grid, x, y)) {
					num_changed += 1;
				}
			}
		}
	}
	print_grid(&grid);

	return 0;
}
