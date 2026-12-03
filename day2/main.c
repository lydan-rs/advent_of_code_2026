#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

int char_to_idx(char c) {
	switch (c) {
		case 'r':
			return 0;
		case 'o':
			return 1;
		case 'y':
			return 2;
		case 'g':
			return 3;
		case 'b':
			return 4;
		case 'v':
			return 5;
		default:
			printf("Invalid char: %c\n", c);
			exit(1);
	}
}

int nmod(int n, int mod) {
	if (n<0) {
		n = mod + n;
	}
	return n%mod;
}

int distance(char from, char to) {
	int idxf = char_to_idx(from);
	int idxt = char_to_idx(to);
	int d = nmod(idxt-idxf, 6);
	if (d==0) { d = 6; }
	return d;
}

int main(int argc, char *argv[])
{
	FILE *file = fopen("day2_input.txt", "r");
	if (file == NULL){
		perror("Error opening file.");
		goto cleanup;
	}

	int waypoint_count[6] = {1,0,0,0,0,0};
	
	int dist = 0;
	char prev_char = 'r';
	char cur_char;
	while ((cur_char = fgetc(file)) != EOF) {
		if (isalpha(cur_char)){
			// printf("Current char: %d\n", cur_char);
			dist += distance(prev_char, cur_char);
			prev_char = cur_char;
			waypoint_count[char_to_idx(cur_char)] += 1;
		}
	}

	// Max dist: First add cost of transitions between same points.
	int max_dist = 0;
	for (int i=0; i<6; i++){
		if (waypoint_count[i] > 0) {
			max_dist += 6*(waypoint_count[i]-1);
		}
	}

	// Max dist: Second add cost of most distant transitions.
	// Careful to consider that the further waypoint might not be included.
	int t = 5;
	int f = 0;
	while (t > 0) {
		if (waypoint_count[t] > 0) {
			max_dist += nmod(t-f, 6);
			f=t;
		}
		t -= 1;
	}

	printf("Distance travelled: %d\n", dist);
	printf("Max Dist Potential: %d\n", max_dist);
	

cleanup:
	if (file != NULL){
		fclose(file);
	}

	return 0;
}
