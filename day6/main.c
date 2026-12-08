#include <assert.h>
#include <math.h>
#include <stdio.h>
#include "stb_ds.h"

typedef struct {
	int *data;
	int width;
	int height;
} Array2d;

Array2d array2d_init(int width, int height) {
	assert(width > 0);
	assert(height > 0);
	int* data = malloc(sizeof(int) * width * height);
	for (int i=0; i<(width*height); i++) {
		data[i] = -1;
	}
	Array2d out = {
		.data = data,
		.width = width,
		.height = height,
	};
	return out;
}

void array2d_free(Array2d *arr) {
	if (arr == NULL) { return; }
	free(arr->data);
	arr->width = 0;
	arr->height = 0;
}

void array2d_set_at(Array2d *arr, int x, int y, int value) {
	assert(arr != NULL);
	assert(x < arr->width && x >= 0);
	assert(y < arr->height && y >= 0);

	int index = (y*arr->width)+x;
	arr->data[index] = value;
} 

int array2d_get_at(Array2d *arr, int x, int y) {
	assert(arr != NULL);
	assert(x < arr->width && x >= 0);
	assert(y < arr->height && y >= 0);

	int index = (y*arr->width)+x;
	return arr->data[index];
} 

typedef struct {
	int key;
	int value[4];
	int adj_count;
} Node;

void node_add_neighbour(Node* node, int neighbour) {
	for (int i=0; i<4; i++) {
		int v = node->value[i];
		if (v == neighbour) { 
			return;
		} else if (v == -1) {
			assert(node->adj_count < 4);
			node->value[i] = neighbour;
			node->adj_count = i+1;
			return;
		}
	}
	assert(1==0);
}

void add_node(Node** map_ptr, int id, int n1, int n2, int n3, int n4) {

		Node new_node = {
			.key = id,
			.value = {n1, n2, n3, n4}
		};
		for (int i=0; i<4; i++) { 
			if (new_node.value[i] != -1) {
				new_node.adj_count += 1; 
			}
		}

		Node *node = hmgetp_null(*map_ptr, new_node.key);
		// If key is not already in the map, add it.
		if (node == NULL) {
			hmputs(*map_ptr, new_node);
			node = hmgetp_null(*map_ptr, new_node.key);
		// Else, another node has already added it through adjacency.
		// Then we just add the adjacency list that we've read to the 
		// existing one.
		} else {
			for (int i=0; i<new_node.adj_count; i++) {
				node_add_neighbour(node, new_node.value[i]);
			}
		}

		for (int i=0; i<node->adj_count; i++) {
			int node_key = node->key;
			int adj_key = node->value[i];
			Node *adj = hmgetp_null(*map_ptr, adj_key);
			// If the adjacent key doesn't already exist, add it and add
			// the current node as an adjacent key.
			if (adj == NULL) {
				Node new_adj = {
					.key = adj_key,
					.value = {node_key, -1, -1, -1},
					.adj_count = 1,
				};
				hmputs(*map_ptr, new_adj);
			// Otherwise add current node to adjacent's adjacency list.
			} else {
				node_add_neighbour(adj, node_key);
			}
		}

}

int common_exclusive(Node *node1, Node *node2, int ex_id) {
	assert(node1 != NULL);
	assert(node2 != NULL);

	for (int i=0; i<node1->adj_count; i++) {
		for (int j=0; j<node2->adj_count; j++) {
			int id1 = node1->value[i];
			int id2 = node2->value[j];

			if (id1==id2 && id1!=ex_id){
				return id1;
			}
		}
	}
	return -1;
}

int main(int argc, char** argv) {
	Node* adjacnency_map = NULL;
	int id, n1,n2, n3, n4;
	int ret;
	while ((ret = scanf("%d %d %d %d %d", &id, &n1, &n2, &n3, &n4)) != EOF) {
		add_node(&adjacnency_map, id, n1, n2, n3, n4);
	}
	
	int num_nodes = hmlen(adjacnency_map);
	int edge_length = (int)sqrt((double)num_nodes);
	assert(edge_length*edge_length == num_nodes);
	printf("Node count: %ld\n", hmlen(adjacnency_map));
	
	Array2d arr = array2d_init(edge_length, edge_length);

	// Fill first corner with first node that has only 2 connections;
	int root_key = -1;
	for (int i=0; i<num_nodes; i++) {
		if (adjacnency_map[i].adj_count == 2) {
			root_key = adjacnency_map[i].key;
			array2d_set_at(&arr, 0, 0, root_key);
			break;
		}
	}

	// Step 1: Fill edges
	{
		Node *node = hmgetp_null(adjacnency_map, root_key);
		array2d_set_at(&arr, 1, 0, node->value[0]);
		array2d_set_at(&arr, 0, 1, node->value[1]);

		// Top Edge
		for (int i=2; i<edge_length; i++) {
			Node *left = hmgetp_null(adjacnency_map, array2d_get_at(&arr, i-1, 0));
			for (int a=0; a<left->adj_count; a++) {
				int this_key = left->value[a];
				Node *this = hmgetp_null(adjacnency_map, this_key);
				int target_count = 3;
				if (i == edge_length-1) { target_count = 2; }
				if (this->adj_count==target_count && this_key != array2d_get_at(&arr, i-2, 0)) {
					array2d_set_at(&arr, i, 0, this_key);
					break;
				}
			}
		}

		// Left Edge
		for (int i=2; i<edge_length; i++) {
			Node *above = hmgetp_null(adjacnency_map, array2d_get_at(&arr, 0, i-1));
			for (int a=0; a<above->adj_count; a++) {
				int this_key = above->value[a];
				Node *this = hmgetp_null(adjacnency_map, this_key);
				int target_count = 3;
				if (i == edge_length-1) { target_count = 2; }
				if (this->adj_count==target_count && this_key != array2d_get_at(&arr, 0, i-2)) {
					array2d_set_at(&arr, 0, i, this_key);
					break;
				}
			}
		}
		
	}
	// Step 2: Fill interior
	
	{
		for (int y=1; y<arr.height; y++) {
			for (int x=1; x<arr.width; x++) {
				int left = array2d_get_at(&arr, x-1, y);
				int top  = array2d_get_at(&arr, x, y-1);
				int tl   = array2d_get_at(&arr, x-1, y-1);

				Node *ln = hmgetp_null(adjacnency_map, left);
				Node *tn = hmgetp_null(adjacnency_map, top);

				int this = common_exclusive(tn, ln, tl);
				assert(this != -1);
				array2d_set_at(&arr, x, y, this);
			}
		}
	}

	int mid_point = (edge_length/2)+1;
	printf("Edge Length: %d\n", edge_length);
	printf("Mid Point: %d\n", mid_point);
	printf("Middle ID: %d\n", array2d_get_at(&arr, mid_point-1, mid_point-1));

	

	// // Print Map
	// for (int y=0; y<arr.height; y++) {
	// 	for (int x=0; x<arr.width; x++) {
	// 		printf("%4d", array2d_get_at(&arr, x, y));
	// 		if (x < arr.width-1) { printf("-"); }
	// 	}
	// 	printf("\n");
	// 	if (y < arr.height-1) {
	// 		for (int x=0; x<arr.width; x++) {
	// 			printf("  |  ");
	// 		}
	// 		printf("\n");
	// 	}
	// }

	array2d_free(&arr);
	hmfree(adjacnency_map);

	return 0;
}
