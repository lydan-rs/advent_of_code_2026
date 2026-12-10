#include <assert.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define INPUT_WIDTH 140

typedef struct {
	int x;
	int y;
} Position;

typedef struct {
	Position pos[INPUT_WIDTH*INPUT_WIDTH];
	size_t stack_top;
} PosStack;

typedef struct {
	char data[INPUT_WIDTH*INPUT_WIDTH];
	size_t width;
	size_t height;
	size_t trace_length;
} Grid;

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
	UNKNOWN = 1 << 9,
} TRACE_TYPE;


typedef enum {
	LEFT  = 1 << 0,
	RIGHT = 1 << 1,
	UP    = 1 << 2,
	DOWN  = 1 << 3,
} DIRECTION;

TRACE_TYPE trace_at(Grid* grid, int x, int y);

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

bool trace_is_unknown(TRACE_TYPE t) {
	TRACE_TYPE t_conv = char_to_trace(trace_to_char(t));
	return t_conv == UNKNOWN;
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
	int w = grid->width;
	int h = grid->height;
	int trace_length = w*h;
	for (int y=0; y<h; y++) {
		for (int x=0; x<w; x++) {
			TRACE_TYPE ct = trace_at(grid, x, y);
			if (ct == OBS) {
				trace_length -= 1;
			}
		}
	}
	grid->trace_length = trace_length;
	
}

TRACE_TYPE trace_at(Grid* grid, int x, int y) {
	return char_to_trace(char_at(grid, x, y));
}

TRACE_TYPE find_connection_traces(TRACE_TYPE l, TRACE_TYPE r, TRACE_TYPE t, TRACE_TYPE b){
	TRACE_TYPE possible_traces = 0;
	// This bit figures out if traces can be connected.
	// Eg if the top and bottom traces connect into the 
	// middle cell, then a vertical connection is an option.
	TRACE_TYPE to = t & (VERT|RTB|LTB);
	TRACE_TYPE bo = b & (VERT|RTA|LTA);
	TRACE_TYPE lo = l & (HORIZ|RTA|RTB);
	TRACE_TYPE ro = r & (HORIZ|LTA|LTB);
	if ( to && bo ) { possible_traces = possible_traces|VERT;  }
	if ( to && lo ) { possible_traces = possible_traces|LTA;   }
	if ( to && ro ) { possible_traces = possible_traces|RTA;   }
	if ( lo && ro ) { possible_traces = possible_traces|HORIZ; }
	if ( bo && lo ) { possible_traces = possible_traces|LTB;   }
	if ( bo && ro ) { possible_traces = possible_traces|RTB;   }

	return possible_traces;
}

TRACE_TYPE find_avoiding_traces(TRACE_TYPE l, TRACE_TYPE r, TRACE_TYPE t, TRACE_TYPE b){
	TRACE_TYPE possible_traces = 0;
	// This bit figures out if surrounding cells steer in any direction.
	// Eg, if both left and right are obsticles, then that suggests that 
	// a vertical trace should happen.
	TRACE_TYPE tc = t & (ERROR|OBS|HORIZ|LTA|RTA);
	TRACE_TYPE bc = b & (ERROR|OBS|HORIZ|LTB|RTB);
	TRACE_TYPE lc = l & (ERROR|OBS|VERT|LTA|LTB);
	TRACE_TYPE rc = r & (ERROR|OBS|VERT|RTA|RTB);
	if ( lc && rc ) { possible_traces = possible_traces|VERT;  }
	if ( tc && bc ) { possible_traces = possible_traces|HORIZ; }
	if ( tc && lc ) { possible_traces = possible_traces|RTB;   }
	if ( tc && rc ) { possible_traces = possible_traces|LTB;   }
	if ( bc && lc ) { possible_traces = possible_traces|RTA;   }
	if ( bc && rc ) { possible_traces = possible_traces|LTA;   }

	return possible_traces;
}

TRACE_TYPE find_all_traces(TRACE_TYPE l, TRACE_TYPE r, TRACE_TYPE t, TRACE_TYPE b){
	TRACE_TYPE possible_traces = (VERT|HORIZ|LTA|RTA|LTB|RTB);

	if ( l & (OBS|ERROR|UNKNOWN|VERT|LTA|LTB) )  { possible_traces = possible_traces & ~(HORIZ|LTB|LTA); }
	if ( r & (OBS|ERROR|UNKNOWN|VERT|RTA|RTB) )  { possible_traces = possible_traces & ~(HORIZ|RTB|RTA); }
	if ( t & (OBS|ERROR|UNKNOWN|HORIZ|LTA|RTA) ) { possible_traces = possible_traces & ~(VERT|RTA|LTA); }
	if ( b & (OBS|ERROR|UNKNOWN|HORIZ|LTB|RTB) ) { possible_traces = possible_traces & ~(VERT|LTB|RTB); }
	
	// Prunning branches. Similar to what done in the other two functions. But we do it in here and it makes
	// the process instant some how.
	if (l & (HORIZ|RTA|RTB)) possible_traces &= (HORIZ|LTA|LTB);
	if (r & (HORIZ|LTA|LTB)) possible_traces &= (HORIZ|RTA|RTB);
	if (t & (VERT|RTB|LTB))  possible_traces &= (VERT|RTA|LTA);
	if (b & (VERT|RTA|LTA))  possible_traces &= (VERT|RTB|LTB);

	return possible_traces;
}

char decide_char(char l, char r, char t, char b) {
	TRACE_TYPE possible_traces = 0;
	// printf("%c %c %c %c\n", l, r, t, b);
	TRACE_TYPE lt = char_to_trace(l);
	TRACE_TYPE rt = char_to_trace(r);
	TRACE_TYPE tt = char_to_trace(t);
	TRACE_TYPE bt = char_to_trace(b);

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

	TRACE_TYPE l = trace_at(grid, x-1, y);
	TRACE_TYPE r = trace_at(grid, x+1, y);
	TRACE_TYPE t = trace_at(grid, x, y-1);
	TRACE_TYPE b = trace_at(grid, x, y+1);

	char result = c;

	TRACE_TYPE types = find_connection_traces(l, r, t, b) | find_avoiding_traces(l, r, t, b);

	if (types == 0) {
		result = trace_to_char(DAMG);
		return false;
	} else if (char_to_trace(trace_to_char(types)) == UNKNOWN) {
		result = trace_to_char(UNKNOWN);
	} else {
		result = trace_to_char(types);
	}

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




DIRECTION direction_invert(DIRECTION d){
	if (d == LEFT)  { return RIGHT; }
	if (d == RIGHT) { return LEFT; }
	if (d == UP)    { return DOWN; }
	if (d == DOWN)  { return UP; }
	assert(false);
}

void move(DIRECTION d, int* x, int* y) {
	switch (d) {
		case LEFT:
			*x -= 1;
			return;
		case RIGHT:
			*x += 1;
			return;
		case UP:
			*y -= 1;
			return;
		case DOWN:
			*y += 1;
			return;
		default:
			assert(false);
	}
}

bool move_is_valid(TRACE_TYPE from, TRACE_TYPE to, DIRECTION d) {

	switch (d) {
		case UP:
			if (from&(VERT|RTA|LTA) && to&(VERT|RTB|LTB) ) { return true; }
			break;
		case DOWN:
			if (from&(VERT|RTB|LTB) && to&(VERT|RTA|LTA) ) { return true; }
			break;
		case LEFT:
			if (from&(HORIZ|LTA|LTB) && to&(HORIZ|RTB|RTA) ) { return true; }
			break;
		case RIGHT:
			if (from&(HORIZ|RTA|RTB) && to&(HORIZ|LTA|LTB) ) { return true; }
			break;
		default:
			assert(false);
	}


	return false;
}


DIRECTION pick_next_direction(TRACE_TYPE current, DIRECTION from_dir) {
	switch (current) {
		case HORIZ:
			if (from_dir==LEFT) { return RIGHT; } else { return LEFT; }
			break;
		case LTB:
			if (from_dir==LEFT) { return DOWN; } else { return LEFT; }
			break;
		case LTA:
			if (from_dir==LEFT) { return UP; } else { return LEFT; }
			break;
		case VERT:
			if (from_dir==DOWN) { return UP; } else { return DOWN; }
			break;
		case RTA:
			if (from_dir==RIGHT) { return UP; } else { return RIGHT; }
			break;
		case RTB:
			if (from_dir==RIGHT) { return DOWN; } else { return RIGHT; }
			break;
		default:
			assert(false);
	}
	assert(false);
}

bool detect_loop(Grid* grid, int start_x, int start_y, int* length) {
	int w = grid->width;
	int h = grid->height;
	int trace_length = grid->trace_length;
	int x, y;
	DIRECTION next_direction;

	x = start_x;
	y = start_y;
	// Pick starting direction.
	switch (trace_at(grid, x, y)) {
		case VERT:
		case RTA:
		case LTA:
			next_direction = UP;
			break;
		case LTB:
		case RTB:
			next_direction = DOWN;
			break;
		case HORIZ:
			next_direction = RIGHT;
			break;
		default:
			assert(false);
	}

	for (size_t i=0; i<trace_length; i++) {
		*length = i+1;
		char fc = char_at(grid, x, y);
		TRACE_TYPE from = trace_at(grid, x, y);
		move(next_direction, &x, &y);
		char tc = char_at(grid, x, y);
		TRACE_TYPE to = trace_at(grid, x, y);

		if (!move_is_valid(from, to, next_direction)) {
			return false; 
		}
		if (x==start_x && y==start_y) { 
			return true;	
		}
		next_direction = pick_next_direction(to, direction_invert(next_direction));
	}

	return true;
}


bool grid_is_valid(Grid* grid, int start_x, int start_y) {
	int w = grid->width;
	int h = grid->height;
	int trace_length = grid->trace_length;
	int length = 0;
	bool loop_present = detect_loop(grid, start_x, start_y, &length);
	if (loop_present && length == trace_length) {
		return true;
	} 
	return false;

	// int x, y;
	// DIRECTION next_direction;
	//
	//
	//
	// x = start_x;
	// y = start_y;
	// // Pick starting direction.
	// switch (trace_at(grid, x, y)) {
	// 	case VERT:
	// 	case RTA:
	// 	case LTA:
	// 		next_direction = UP;
	// 		break;
	// 	case LTB:
	// 	case RTB:
	// 		next_direction = DOWN;
	// 		break;
	// 	case HORIZ:
	// 		next_direction = RIGHT;
	// 		break;
	// 	default:
	// 		assert(false);
	// }
	//
	// // Validation
	// // Follow the trace from any starting trace cell.
	// // Failure conditions:
	// // 1 - Trace runs into an obsitcle or closed trace.
	// // 2 - We reach the start position in fewer steps than expected.
	// // 3 - We do not reach the start position in the steps expected.
	// for (size_t i=0; i<trace_length; i++) {
	// 	char fc = char_at(grid, x, y);
	// 	TRACE_TYPE from = trace_at(grid, x, y);
	// 	move(next_direction, &x, &y);
	// 	char tc = char_at(grid, x, y);
	// 	TRACE_TYPE to = trace_at(grid, x, y);
	//
	// 	if (!move_is_valid(from, to, next_direction)) {
	// 		// printf("Movde from %c to %c is illegal.\n", fc, tc);
	// 		return false; 
	// 	}
	// 	if (x==start_x && y==start_y && i<(trace_length-1)) { 
	// 		// printf("Reached starting position too early. Short loop present.\n");
	// 		return false;	
	// 	}
	// 	next_direction = pick_next_direction(to, direction_invert(next_direction));
	// }
	//
	// if (x != start_x || y != start_y) {
	// 	// printf("Failed to reach the starting position. Short loop present.\n");
	// 	return false;
	// }
	//
	// return true;
}

void find_next_trace_of_type(Grid* grid, int *x, int *y, TRACE_TYPE type) {
	int x_start = *x;
	int y_start = *y;

	// Move start forward 1 (we are finding next damaged after
	// and not including start).
	// If the x component goes to far, then we wrap back to the
	// next row down.
	x_start += 1;
	if (x_start >= grid->width) {
		x_start = 0;
		y_start += 1;

	}

	*x = -1;
	*y = -1;

	for (int _y=y_start; _y<grid->height; _y++) {
		for (int _x=x_start; _x<grid->width; _x++) {
			if (trace_at(grid, _x, _y) & type) {
				*x = _x;
				*y = _y;
				return;
			}
		}
		x_start = 0;
	}
}

void find_first_damaged(Grid* grid, int* x, int* y) {
	*x = -1;
	*y = 0;
	find_next_trace_of_type(grid, x, y, DAMG);
}

void find_first_trace(Grid* grid, int* x, int* y) {
	*x = -1;
	*y = 0;
	find_next_trace_of_type(grid, x, y, (HORIZ|VERT|RTA|LTA|RTB|LTB));
}


bool recursive_search(Grid* grid, PosStack* stack, size_t idx);

bool handle_trace(Grid* grid, PosStack* stack, size_t idx, TRACE_TYPE type) {
	int x = stack->pos[idx].x;
	int y = stack->pos[idx].y;
	int loop_length = 0;

	set_at(grid, x, y, trace_to_char(type));
	
	// Early check for loop.

	if (idx+1 == stack->stack_top) {
		// printf("Evaluating grid from cell %d %d\n", x, y);
		bool valid_path = grid_is_valid(grid, x, y);
		if (valid_path) {
			return true;
		}
	} else {
		bool loop_present = detect_loop(grid, x, y, &loop_length);
		if (loop_present) {
			set_at(grid, x, y, trace_to_char(DAMG));
			return false;
		}
		bool success = recursive_search(grid, stack, idx+1);
		if (success){ return true; }
	}



	set_at(grid, x, y, trace_to_char(DAMG));
	return false;
}

bool recursive_search(Grid* grid, PosStack* stack, size_t idx) {
	int x = stack->pos[idx].x;
	int y = stack->pos[idx].y;
	int next_x = stack->pos[idx+1].x;
	int next_y = stack->pos[idx+1].y;
	TRACE_TYPE candidate_traces;
	TRACE_TYPE trace_list[] = {VERT, HORIZ, RTB, RTA, LTB, LTA};
	size_t list_len = 6;
	TRACE_TYPE l = trace_at(grid, x-1, y);
	TRACE_TYPE r = trace_at(grid, x+1, y);
	TRACE_TYPE t = trace_at(grid, x, y-1);
	TRACE_TYPE b = trace_at(grid, x, y+1);
	

	candidate_traces = find_all_traces(l, r, t, b);
	for (size_t i=0; i<list_len; i++) {
		TRACE_TYPE type = trace_list[i];
			if ((candidate_traces & type)) {
				bool success = handle_trace(grid, stack, idx, type);
				if (success) { return true; }
		}
	}

	set_at(grid, x, y, trace_to_char(DAMG));
	return false;
}

void grid_full_solve(Grid* grid) {
	partial_solve(grid);
	int x = -1; 
	int y = -1;
	PosStack stack;
	stack.stack_top = 0;

	find_first_damaged(grid, &x, &y);
	if (x==-1 || y==-1) {
		printf("WARNING: Grid is already full. Unable to steps to solve.\n");
		return;
	}

	while (x != -1 && y != -1) {
		// printf("Appending %d %d\n", x, y);
		Position pos = {x, y};
		stack.pos[stack.stack_top] = pos;
		stack.stack_top += 1;
		find_next_trace_of_type(grid, &x, &y, DAMG);
	}





	int start_x = stack.pos[0].x;
	int start_y = stack.pos[0].y;
	printf("Starting at %d %d\n", start_x, start_y);

	bool is_valid = recursive_search(grid, &stack, 0);
	if (is_valid) {
		printf("Grid solution found!!\n");
	} else {
		printf("No solution found.\n");
	}
}



void test_validator(const char* filename) {
	printf("----------------\n");
	printf("Grid File: %s\n", filename);

	Grid grid  = {.width = 0, .height = 0};
	size_t print_time = 0;

	read_grid(&grid, filename);

	int start_x;
	int start_y; 
	find_first_trace(&grid, &start_x, &start_y);

	bool is_valid = grid_is_valid(&grid, start_x, start_y);
	if (is_valid) {
		printf("Grid %s is valid.\n", filename);
		print_time = grid_print_time(&grid);
		printf("Print time: %ld\n", print_time);
	} else {
		printf("Grid %s IS NOT valid.\n", filename);
	}
}


void read_and_solve(const char* filename, bool full_solve, bool print_grid) {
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

	if (full_solve) {
		grid_full_solve(&grid);

		if (print_grid) {
			printf("Solve\n");
			grid_print(&grid);
			printf("\n");
		}
	} else {
		partial_solve(&grid);

		if (print_grid) {
			printf("Pre-solve\n");
			grid_print(&grid);
			printf("\n");
		}
	}



	print_time = grid_print_time(&grid);
	printf("Print time: %ld\n", print_time);
	printf("----------------\n\n");
}

int main(int argc, char** argv) {
	// read_and_solve("example1.txt", false, true);
	// read_and_solve("example2.txt", false, true);
	// read_and_solve("example3.txt", false, true);
	//
	// read_and_solve("day9_input.txt", false, false);

	read_and_solve("example1.txt", true, false);
	read_and_solve("example2.txt", true, false);
	read_and_solve("day9_input.txt", true, false);

	TRACE_TYPE t = find_all_traces(HORIZ, DAMG, OBS, DAMG);
	printf("%d\n", t);
	// test_validator("example3.txt");
	// test_validator("example1.txt");
	// test_validator("example1_solved.txt");
	// test_validator("example2.txt");
	// test_validator("example2_solved.txt");
	// test_validator("day9_input.txt");

	return 0;
}
