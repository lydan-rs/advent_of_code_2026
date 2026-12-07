#include <assert.h>
#include <stdio.h>
#include "stb_ds.h"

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

int main(int argc, char** argv) {
	Node* adjacnency_map = NULL;
	int id, n1,n2, n3, n4;
	int ret;
	while ((ret = scanf("%d %d %d %d %d", &id, &n1, &n2, &n3, &n4)) != EOF) {
		add_node(&adjacnency_map, id, n1, n2, n3, n4);
	}

	printf("Node count: %ld\n", hmlen(adjacnency_map));
	

	hmfree(adjacnency_map);

	return 0;
}
