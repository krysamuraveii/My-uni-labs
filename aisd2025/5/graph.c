#include <stdio.h>
#include <stdlib.h>
#include "graph.h"
#include <limits.h>

typedef struct{
	int from;
	int to;
}Edge;

int are_neighbours(Vertex *a, Vertex *b){
	int x = abs(a->x - b->x);
	int y = abs(a->y - b->y);
	return ((x == 1 && y == 0) || (x == 0 && y == 1));
}

int change_type(Vertex *vertex, int new_type){
	if(!vertex){
		return 1;
	}
	vertex->type = new_type;
	return 0;
}

int new_capacity(Graph *graph){
	if (graph->size >= graph->capacity){
		int new_capacity;
		if (graph->capacity == 0){
			new_capacity = 1;
		}
		else{
			new_capacity = graph->capacity * 2;
		}
		Vertex * new_vertices = realloc(graph->vertices, sizeof(Vertex) * new_capacity);
		if (!new_vertices){
			return 1;
		}
		for(int i = graph->capacity; i < new_capacity; i++){
			new_vertices[i].edges = NULL;
		}
		graph->vertices = new_vertices;
		for(int i = 0; i <graph->size; i++){
			int *new_edges = realloc(graph->vertices[i].edges, sizeof(int) * new_capacity);
			if (!new_edges){
				return 1;
			}
			for(int j = graph->capacity; j < new_capacity; j++){
				new_edges[j] = 0;
			}
			graph->vertices[i].edges = new_edges;
		}
		graph->capacity = new_capacity;
	}
	return 0;
}

void free_graph(Graph *graph){
	if(!graph){
		return;
	}
	int num = graph->size;
	for(int i = 0; i < num; i++){
		free(graph->vertices[i].edges);
	}
	free(graph->vertices);
	free(graph);
}

int init_graph(Graph **graph){
	(*graph) = malloc(sizeof(Graph));
	if (!(*graph)){
		return 1;
	}
	(*graph)->size = 0;
	(*graph)->capacity = 10;
	(*graph)->vertices = malloc(sizeof(Vertex)*(*graph)->capacity);
	if (!(*graph)->vertices){
		free((*graph));
		return 1;
	}
	return 0;
}

int add_edge(Graph *graph, int from, int to){
	if(from >= graph->size || to>=graph->size){
		return 1;
	}
	if (!are_neighbours(&graph->vertices[from], &graph->vertices[to])){
		return 1;
	}
	graph->vertices[from].edges[to] = 1;
	graph->vertices[to].edges[from] = 1;
	return 0;	
}

int add_vertex(Graph *graph, int x, int y, int type){
	if (new_capacity(graph)){
		return 1;
	}
	int idx = graph->size;
	graph->vertices[idx].x = x;
	graph->vertices[idx].y = y;
	graph->vertices[idx].type = type;
	graph->vertices[idx].edges = malloc(sizeof(int)*graph->capacity);
	if (!graph->vertices[idx].edges){
		return 1;
	}
	for(int i =0; i<graph->capacity; i++){
		graph->vertices[idx].edges[i] = 0;	
	}
	graph->size++;
	return 0;
}

void graph_bfs(Graph *graph, int start){
	if(start < 0 || start>=graph->size){
		return;
	}
	int *visited = malloc(sizeof(int) * graph->size);
	if (!visited){
		return;
	}
	for(int i = 0; i <graph->size; i++){
		visited[i] = 0;
	}
	int *queue = malloc(sizeof(int) * graph->size);
	if(!queue){
		free(visited);
		return;
	}
	int front = 0, pred = 0;
	queue[pred++] = start;
	visited[start] = 1;
	printf("BFS from vertex %d:\n", start);
	while (front < pred){
		int cur = queue[front++];
		printf("Vertex %d: (%d, %d)\n", cur, graph->vertices[cur].x, graph->vertices[cur].y);
		for(int i = 0; i < graph->size; i++){
			if (graph->vertices[cur].edges[i] && visited[i] == 0){
				visited[i] = 1;
				queue[pred++] = i;
			}
		}
	}
	free(queue);
	free(visited);
}

int edge_delete(Graph *graph, int from, int to){
	if (from >= graph->size || to >= graph->size){
		return 1;
	}
	graph->vertices[from].edges[to] = 0;
	graph->vertices[to].edges[from] = 0;
	return 0;
}

int vertex_delete(Graph *graph, int number){
	if (number < 0 || number >= graph->size){
		return 1;
	}
	free(graph->vertices[number].edges);
	for(int i = 0; i < graph->size; i++){
		if(i == number){
			continue;
		}
		for(int j = number; j < graph->capacity - 1; j++){
			graph->vertices[i].edges[j] = graph->vertices[i].edges[j+1];
		}
		graph->vertices[i].edges[graph->capacity-1] = 0;
	}
	for (int i = number; i < graph->size - 1; i++){
		graph->vertices[i] = graph->vertices[i+1];
	}
	graph->size--;
	return 0;
}

void graph_print(Graph *graph){
	if (!graph){
		return;
	}
	printf("Graph: %d vertices\n", graph->size);
	for(int i = 0; i < graph->size; i ++){
		printf("Vertex %d (%d, %d) type: %d\n", i, graph->vertices[i].x, graph->vertices[i].y, graph->vertices[i].type);
	}
	printf("     ");
	for(int i = 0; i<graph->size; i++){
		printf("%3d ", i);
	}
	printf("\n");
	printf("   ");
	for(int j = 0; j < graph->size; j++){
		printf("----");
	}
	printf("\n");
	for(int i = 0; i < graph->size; i++){
		printf("%3d |", i);
		for(int j = 0; j <graph->size; j++){
			printf("%3d ", graph->vertices[i].edges[j]);
		}
		printf("\n");
	}
}

Vertex **shortest_path(Graph *graph, int from, int to, int *count){
	if (!graph || from>=graph->size || to>=graph->size || from < 0 || to < 0){
		*count = 0;
		return NULL;
	}
	int size = graph->size;
	int *dist = malloc(size * sizeof(int));
	int *pred = malloc(size * sizeof(int));
	int *visited = malloc(size * sizeof(int));	
	if (!dist || !pred || !visited){
		free(dist);
		free(pred);
		free(visited);
		*count = 0;
		return NULL;
	}
	for (int i = 0; i < size; i++){
		dist[i] = INT_MAX;
		pred[i] = -1;
		visited[i] = 0;
	}
	dist[from] = 0;
	for (int i = 0; i < size; i++){
		int flag = -1;
		int min_dist = INT_MAX;
		for (int j = 0; j < size; j++){
			if (!visited[j] && dist[j] < min_dist){
				min_dist = dist[j];
				flag = j;
			}
		}
		if (flag == -1){
			break;
		}
		visited[flag] = 1;
		if (flag == to){
			break;
		}
		for (int j = 0; j < size; j++){
			if (graph->vertices[flag].edges[j] != 0 && !visited[j]){
				int weight = graph->vertices[flag].edges[j];
				if (dist[flag] != INT_MAX && dist[flag] + weight < dist[j]){
					dist[j] = dist[flag] + weight;
					pred[j] = flag;
				}
			}
		}
	}
	if (dist[to] == INT_MAX){
		*count = 0;
		free(dist);
		free(pred);
		free(visited);
		return NULL;
	}
	int len = 0;
	int cur = to;
	while(cur != -1){
		len++;
		cur = pred[cur];
	}
	Vertex **path = malloc(len * sizeof(Vertex*));
	if (!path){
		free(dist);
		free(pred);
		free(visited);
		*count = 0;
		return NULL;
	}
	cur = to;
	for (int  i = len-1; i >=0; i--){
		path[i] = &graph->vertices[cur];
		cur = pred[cur];
	}
	*count = len;
	free(pred);
	free(dist);
	free(visited);
	return path;
}

void vector_print(Vertex **vector, int count){
	if (!vector){
		return;
	}	
	for(int i = 0; i < count; i++){
		printf("(%d, %d)", vector[i]->x, vector[i]->y);
	}
	printf("\n");
}

int find(int pred[], int i){
	if (pred[i] != i){
		pred[i] = find(pred, pred[i]);
	}
	return pred[i];
}

void union_set(int pred[], int x, int y){
	int rootx = find(pred, x);
	int rooty = find(pred, y);
	pred[rooty] = rootx;
}

void modify_graph(Graph *graph){
	if (!graph || graph->size == 0){
		return;
	}
	int max = (graph->size *(graph->size-1))/2;
	Edge *edges = malloc(max * sizeof(Edge));
	if (!edges){
		return;
	}
	int count = 0;
	for (int i = 0; i <graph->size; i++){
		for (int j = i+1; j < graph->size; j++){
			if(graph->vertices[i].edges[j] && are_neighbours(&graph->vertices[i], &graph->vertices[j])){
				edges[count].from = i;
				edges[count].to = j;
				count++;
			}
		}
	}
	int *pred = malloc(graph->size * sizeof(int));
	if (!pred){
		free(edges);
		return;
	}
	for (int i = 0; i < graph->size; i ++){
		pred[i] = i;
	}
	int **keep = malloc(graph->size * sizeof(int*));
	for (int  i = 0; i <graph->size; i++){
		keep[i] = calloc(graph->size, sizeof(int));
	}
	int from, to;
	for (int i = 0; i < count; i++){
		from = edges[i].from;
		to = edges[i].to;
		if (find(pred, from) != find(pred, to)){
			union_set(pred, from, to);
			keep[from][to] = 1;
			keep[to][from] = 1;
		}
	}
	for(int i = 0; i < graph->size; i++){
		for(int j = 0; j < graph->size; j++){
			if (graph->vertices[i].edges[j] && !keep[i][j]){
				graph->vertices[i].edges[j] = 0;
			}
		}
	}
	for(int i = 0; i < graph->size; i++){
		free(keep[i]);
	}
	free(keep);
	free(pred);
	free(edges);
} 

void export_dot(Graph *graph, FILE *file){
	if (!graph || !file){
		return;
	}
	for(int i = 0; i < graph->size; i++){
		fprintf(file, " %d[label=\"(%d,%d) ", i, graph->vertices[i].x, graph->vertices[i].y);
		switch(graph->vertices[i].type){
			case 0:
				fprintf(file, "common");
				break;
			case 1:
				fprintf(file, "entrance");
				break;
			case -1:
				fprintf(file, "exit");
				break;
			default: 
				fprintf(file, "unknown");
		}
		fprintf(file, "\"];\n");
	}
	for(int i = 0; i <graph->size; i++){
		for(int j = i+1; j < graph->size; j++){
			if(graph->vertices[i].edges[j]){
				fprintf(file, " %d -> %d;\n", i, j);
			}
		}
	}
}

void print_dot(Graph *graph){
	FILE *file = fopen("graph.dot", "w");
	if (!file){
		return;
	} 
	fprintf(file, "digraph G {\n");
	export_dot(graph, file);
	fprintf(file, "}\n");
	fclose(file);
}
