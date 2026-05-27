#include <stdio.h>
#include <stdlib.h>
#include "graph.h"

int main(){
	Graph *graph = NULL;
	char option = -1;
	int val = 0;
	int count = 0;
	int type = 0;
	int from = 0;
	int to = 0;
	Vertex ** temp = NULL;
	int x = 0;
	int number = 0;
	int y = 0;
	do{
		printf("\n");
		printf("***** MENU *****\n");
		printf("0. Exit\n");
		printf("1. Initialize graph\n");
		printf("2. Add new edge\n");
		printf("3. Add new vertex\n");
		printf("4. Traverse the graph(whether you can go from entrance to exit)\n");
		printf("5. Delete edge\n");
		printf("6. Delete vertex\n");
		printf("7. Print graph(adjacency list)\n");
		printf("8. Find the shortest path\n");
		printf("9. Modify the graph(one path from entrance to exit)\n");
		printf("A. Export .dot file for Graphviz\n");
		printf("\n");
		int input = scanf(" %c", &option);
		if (input == EOF){
			free_graph(graph);
			return 0;
		}
		switch(option){
			case '0':
				printf("Exiting...\n");
				free_graph(graph);
				return 3;
			case '1':
				if (init_graph(&graph) == 0){
					printf("Initialisation successful\n");
				}
				else{
					printf("error\n");
				}
				break;
			case '2':
				printf("Input vertex from: ");
				if (scanf("%d", &from) == EOF){
					free_graph(graph);
					return 3;
				}
				printf("Input vertex to: ");
				if (scanf("%d", &to) == EOF){
					free_graph(graph);
					return 3;
				}
				if (add_edge(graph, from, to) == 0){
					printf("edge added successfully\n");
				}
				else{
					printf("the edge already exists or you cant put an edge here\n");
				}
				break;
			case '3':
				printf("Input x-coord: ");
				if (scanf("%d", &x) == EOF){
					free_graph(graph);
					return 3;
				}
				printf("Input y-coord: ");
				if (scanf("%d", &y) == EOF){
					free_graph(graph);
					return 3;
				}
				printf("Input type of vertex(common - 0, entrance - 1, exit - -1)\n");
				if (scanf("%d", &type) == EOF){
					free_graph(graph);
					return 3;
				}
				val = add_vertex(graph, x, y, type);
				if (val == 0){
					printf("vertex inserted successfully\n");
				}
				else{
					printf("vertex already exists\n");
				}
				break;
			case '4':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				printf("Enter number of entrance: ");
				if (scanf("%d", &number) == EOF){
					free_graph(graph);
					return 3;
				}
				graph_bfs(graph, number);
				break;							
			case '5':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				printf("edge to delete(from): ");
				if (scanf("%d", &from) == EOF){
					free_graph(graph);
					return 3;
				}
				printf("edge to delete(to): ");
				if (scanf("%d", &to) == EOF){
					free_graph(graph);
					return 3;
				}
				val = edge_delete(graph, from, to);
				if (val == 1){
					printf("No such element\n");
				}
				else{
					printf("deleted successfully\n");
				}
				break;
			case '6':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				printf("Number of vertex to delete: ");
				if (scanf("%d", &number) == EOF){
					free_graph(graph);
					return 3;
				}
				val = vertex_delete(graph, number);
				if (val == 0){
					printf("succesfully deleted\n");
				}
				else{
					printf("No vertex!\n");
				}
				break;								
			case '7':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				graph_print(graph);
				break;
			case '8':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				printf("Input entrance: ");
				if (scanf("%d", &from) == EOF){
					free_graph(graph);
					return 3;
				}
				printf("Input exit: ");
				if (scanf("%d", &to) == EOF){
					free_graph(graph);
					return 3;
				}
				count = 0;
				temp = shortest_path(graph, from, to, &count);
				if (temp == NULL){
					printf("error\n");
				}
				else{
					vector_print(temp, count);
				}
				free(temp);
				break;
			case '9':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				modify_graph(graph);
				break;				
			case 'A':
				if (graph == NULL){
					printf("The graph wasn`t initialised!\n");
					break;
				}
				print_dot(graph);
				printf("file graph.dot successfully made\n");
				break;
			default:
				printf("Invalid input\n");
				break;
		}
	}while(option != '0');
	free_graph(graph);
	return 0;
}
