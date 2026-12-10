#include <assert.h>
#include <stddef.h>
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
	ERROR = 1 << 8,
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

size_t char_to_time(char c) {
	switch (c) {
		case '|':
			return 2;
		case '-':
			return 3;
		case 'F':
			return 5;
		case '7':
			return 7;
		case 'L':
			return 11;
		case 'J':
			return 13;
		default:
			return 0;
	}
}

typedef struct {
	char data[INPUT_WIDTH*INPUT_WIDTH];
	size_t width;
	size_t height;
} Grid;

char char_at(Grid* grid, int x, int y) {
	int w = grid->width;
	int h = grid->height;
	if (x<0 || y<0 || x>=w || y>=h) {
		return trace_to_char(OBS);
	}
	int index = (y*w)+x;
	char c = grid->data[index];
	return c;
}

void set_at(Grid* grid, int x, int y, char c) {
	assert(x >= 0 && x < grid->width);
	assert(y >= 0 && y < grid->height);
	int index = (y*grid->width) + x;
	grid->data[index] = c;
}

void grid_print(Grid* grid) {
	for (int y=0; y<grid->height; y++) {
		char* start = grid->data + (y*grid->width);
		fwrite(start, 1, grid->width, stdout);
		fputc('\n', stdout);
	}
}

size_t grid_print_time(Grid* grid) {
	size_t total = 0;
	for (int x=0; x<grid->width; x++) {
		for (int y=0; y<grid->height; y++) {
			size_t pos_factor = 1+y+(1000*x);
			char c = char_at(grid, x, y);
			total += pos_factor * char_to_time(c);
		}
	}
	return total;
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
	 
	fclose(file);
}

char decide_char(char l, char r, char t, char b) {
	TRACE_TYPE possible_traces = 0;
	// printf("%c %c %c %c\n", l, r, t, b);
	TRACE_TYPE lt = char_to_trace(l);
	TRACE_TYPE rt = char_to_trace(r);
	TRACE_TYPE tt = char_to_trace(t);
	TRACE_TYPE bt = char_to_trace(b);
	// printf("%d %d %d %d\n", lt, rt, tt, bt);

	// This bit figures out if traces can be connected.
	// Eg if the top and bottom traces connect into the 
	// middle cell, then a vertical connection is an option.
	TRACE_TYPE to = tt & (VERT|RTB|LTB);
	TRACE_TYPE bo = bt & (VERT|RTA|LTA);
	TRACE_TYPE lo = lt & (HORIZ|RTA|RTB);
	TRACE_TYPE ro = rt & (HORIZ|LTA|LTB);
	if ( to && bo ) { possible_traces = possible_traces|VERT;  }
	if ( to && lo ) { possible_traces = possible_traces|LTA;   }
	if ( to && ro ) { possible_traces = possible_traces|RTA;   }
	if ( lo && ro ) { possible_traces = possible_traces|HORIZ; }
	if ( bo && lo ) { possible_traces = possible_traces|LTB;   }
	if ( bo && ro ) { possible_traces = possible_traces|RTB;   }

	// This bit figures out if surrounding cells steer in any direction.
	// Eg, if both left and right are obsticles, then that suggests that 
	// a vertical trace should happen.
	TRACE_TYPE tc = tt & (ERROR|OBS|HORIZ|LTA|RTA);
	TRACE_TYPE bc = bt & (ERROR|OBS|HORIZ|LTB|RTB);
	TRACE_TYPE lc = lt & (ERROR|OBS|VERT|LTA|LTB);
	TRACE_TYPE rc = rt & (ERROR|OBS|VERT|RTA|RTB);
	if ( lc && rc ) { possible_traces = possible_traces|VERT;  }
	if ( tc && bc ) { possible_traces = possible_traces|HORIZ; }
	if ( tc && lc ) { possible_traces = possible_traces|RTB;   }
	if ( tc && rc ) { possible_traces = possible_traces|LTB;   }
	if ( bc && lc ) { possible_traces = possible_traces|RTA;   }
	if ( bc && rc ) { possible_traces = possible_traces|LTA;   }
	// printf("%d %d %d %d\n", lc, rc, tc, bc);

	// printf("%d\n", possible_traces);
	if (possible_traces == 0) {
		return trace_to_char(DAMG);
	} else if (char_to_trace(trace_to_char(possible_traces)) == UNKNOWN) {
		return trace_to_char(UNKNOWN);
	} else {
		return trace_to_char(possible_traces);
	}
}

bool solve_tile(Grid* grid, int x,  int y) {
	char c = char_at(grid, x, y);
	if (c != trace_to_char(DAMG)) {
		return false;
	}

	char l = char_at(grid, x-1, y);
	char r = char_at(grid, x+1, y);
	char t = char_at(grid, x, y-1);
	char b = char_at(grid, x, y+1);

	// if (x > 0) { l = char_at(grid, x-1, y); }
	// if (x < grid->width-1) { r = char_at(grid, x+1, y); }
	// if (y > 0) { t = char_at(grid, x, y-1); }
	// if (y < grid->height-1) { b = char_at(grid, x, y+1); }

	char result = decide_char(l, r, t, b);
	set_at(grid, x, y, result);	
	if (result == c) {
		return false;
	}
	return true;
}

void partial_solve(Grid* grid) {
	int num_changed = 1;
	while (num_changed > 0){
		num_changed = 0;	
		for (int y=0; y<grid->height; y++) {
			for (int x=0; x<grid->width; x++) {
				if (solve_tile(grid, x, y)) {
					num_changed += 1;
				}
			}
		}
	}
}

void read_and_solve(const char* filename, bool print_grid) {
	printf("----------------\n");
	printf("Grid File: %s\n", filename);
	Grid grid  = {.width = 0, .height = 0};
	size_t print_time = 0;

	read_grid(&grid, filename);
	if (print_grid){
		printf("Input Data\n");
		grid_print(&grid);
		printf("\n");
	}

	partial_solve(&grid);
	if (print_grid) {
		printf("Pre-solve\n");
		grid_print(&grid);
		printf("\n");
	}

	print_time = grid_print_time(&grid);
	printf("Print time: %ld\n", print_time);
	printf("----------------\n\n");
}

int main(int argc, char** argv) {
	read_and_solve("example1.txt", true);
	read_and_solve("example2.txt", true);
	read_and_solve("example3.txt", true);

	read_and_solve("day9_input.txt", false);

	return 0;
}
