#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

typedef struct MyQueue{
	int desk_num;
	List *desks;
}MyQueue;

int check_int(int *data){
	int res = scanf("%d", data);
	if (res == EOF){
		return 3;
	}
	if ((res != 1) || (*data <= 0)){
		scanf("%*[^\n]");
		scanf("%*c");
		return 1;
	}
	return 0;
}

int lpush_queue(List *desk, Passanger passanger){
	Item *curr = calloc(1, sizeof(Item));
	if (!curr){
		return 1;
	}
	curr->pass = passanger;
	curr->next = NULL;
	if(desk->head == NULL){
		desk->head = curr;
	}
	else{
		desk->tail->next = curr;
	}
	desk->tail = curr;
	desk->pass_num++;
	return 0; 
}

int cmp(const void *a, const void *b){
	return (((Passanger*)a)->arrival_time - ((Passanger*)b)->arrival_time);
}

Passanger *sort_passangers(int *pass_num){
	int num  = 0;        
	int input_check = 0;      
	printf("Input the number of passangers: \n");       
	input_check = check_int(&num);        
	if (input_check == 3){                
		return NULL;        
	}        
	while(input_check != 0){                
		printf("error\n");                
		input_check = check_int(&num);                
		if (input_check == 3){                        
			return NULL;                
		}        
	}        
	Passanger * temp = calloc(num, sizeof(Passanger));        
	if(!temp){                
		printf("error\n");                
		return NULL;        
	}        
	for (int i = 0; i < num; i++){                
		Passanger curr;                
		printf("Enter %d passanger's id: \n", i+1);                
		if (scanf("%s", curr.id) == EOF){
			free(temp);
			return NULL;
		}                
		printf("Enter %d passanger's arrival time: \n", i+1);                
		input_check = check_int(&curr.arrival_time);                
		if (input_check == 3){
			free(temp);                        
			return NULL;               
		}                
		while(input_check != 0){                        
			printf("error\n");                        
			input_check = check_int(&curr.arrival_time);                        
			if (input_check == 3){
				free(temp);                                
				return NULL;                        
			}                
		}                
		printf("Enter %d passanger's service time: \n", i+1);                
		input_check = check_int(&curr.service_time);                
		if (input_check == 3){
			free(temp);                        
			return NULL;                
		}                
		while(input_check != 0){                        
			printf("error\n");                        
			input_check = check_int(&curr.service_time);                        
			if (input_check == 3){
				free(temp);                                
				return NULL;                        
			}                
		}                
		temp[i] = curr;        
	}       
	qsort(temp, num, sizeof(Passanger), cmp);        
	*pass_num = num;        
	return temp;
}

int lmake_struct(MyQueue **airport){
	int num = 0;
	int input_check;
	printf("Input the number of desks: \n");
	input_check = check_int(&num);
	if(input_check == 3){
		return 3;
	}
	while(input_check != 0){
		printf("error\n");
		input_check = check_int(&num);
		if (input_check == 3){
			return 3;
		}
	}
	(*airport) = calloc(1, sizeof(MyQueue));
	if (!(*airport)){
		printf("error\n");
		return 1;
	}
	(*airport)->desk_num = num;
	(*airport)->desks = calloc(num, sizeof(List));
	if(!(*airport)->desks){
		free(*airport);
		printf("error\n");
		return 1;
	}
	for(int i = 0; i < num; i++){
		(*airport)->desks[i].pass_num = 0;
		(*airport)->desks[i].head = NULL;
		(*airport)->desks[i].tail = NULL;
	}
	return 0;
}

int lpop_queue(List *list){
	if (list->head == NULL){
		printf("This queue is empty\n");
		return 1;
	}
	Item *pop_item = list->head;
	list->head = pop_item->next;
	free(pop_item);
	if (list->head == NULL){
		list->tail = NULL;
	}
	list->pass_num--;
	return 0;
	
}

int smallest_queue(List *desks, int desk_num){
	int min_index = 0;
	for(int i = 0; i < desk_num; i++){
		if (desks[i].pass_num < desks[min_index].pass_num){
			min_index = i;
		}
	}
	return min_index;
}

void process(MyQueue *airport, Passanger *passangers, int pass_num){
	int curr_time = 0;
	int curr_pass = 0;
	while(curr_pass < pass_num || (airport->desk_num > 0 && curr_time <= passangers[curr_pass-1].arrival_time + passangers[curr_pass-1].service_time)){
		
		for (int i = 0; i < airport->desk_num; i++){
			List *desk = &airport->desks[i];
			while(1){
				if (desk->pass_num > 0 && desk->head->pass.arrival_time + desk->head->pass.service_time <= curr_time){
					lpop_queue(desk);
				}
				else{
					break;
				}	
			}
		}
		while (curr_pass < pass_num && passangers[curr_pass].arrival_time == curr_time){
			int min_index = smallest_queue(airport->desks, airport->desk_num);
			lpush_queue(&airport->desks[min_index], passangers[curr_pass]);
			curr_pass++;
		}
		printf("Time: %d \n", curr_time);
		for (int j = 0; j < airport->desk_num; j++){
			printf("№%d\n", j + 1);
			List *desk = &airport->desks[j];
			Item *curr = desk->head;
			for(int k = 0; k < desk->pass_num; k++){
				Passanger pass = curr->pass;
				printf("%s/%d/%d\n", pass.id, pass.arrival_time, pass.service_time);
				curr = curr->next;
			}
		}
		curr_time++;
	}
}

void lfree_struct(MyQueue *airport){
	int num = airport->desk_num;
	for(int i = 0; i < num; i++){
		Item *curr = airport->desks[i].head;
		while(curr != NULL){
			Item *next = curr->next;
			free(curr);
			curr = next;
		}
	}
	free(airport->desks);
	free(airport);
}


int main(){
	MyQueue *airport = NULL;
	if (lmake_struct(&airport) != 0){
		printf("error");
		return 1;
	}
	int pass_num = 0;
	Passanger *passangers = sort_passangers(&pass_num);
	if (passangers != NULL){
		process(airport, passangers, pass_num);
		free(passangers);
	}
	else{
		lfree_struct(airport);
		return 1;
	}
	lfree_struct(airport);
	return 0;
}
