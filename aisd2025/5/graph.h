#ifndef GRAPH_H
#define GRAPH_H

typedef struct Vertex{
	int x;
	int y;
	int type;
	int *edges;
}Vertex;

typedef struct Graph{
	int capacity;
	int size;
	struct Vertex *vertices;
}Graph;

void free_graph(Graph *graph);
int init_graph(Graph **graph);
int add_edge(Graph *graph, int from, int to);
int add_vertex(Graph *graph, int x, int y, int type);
void graph_bfs(Graph *graph, int start);
int edge_delete(Graph *graph, int from, int to);
int vertex_delete(Graph *graph, int number);
void graph_print(Graph *graph);
Vertex **shortest_path(Graph *graph, int from, int to, int *count);
void vector_print(Vertex **vector, int count);
void modify_graph(Graph *graph);
void print_dot(Graph *graph);
int change_type(Vertex *vertex, int new_type);

#endif
