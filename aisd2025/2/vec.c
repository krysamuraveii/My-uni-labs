#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

typedef struct MyQueue{
	int desk_num;
	Desk *desks;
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

int vpush_queue(Desk *desk, Passanger passanger){
	if (desk->pass_num >= 3){
		printf("This queue is full.\n");
		return 1;
	}	
	desk->queue[desk->tail] = passanger;
	desk->tail = (desk->tail + 1) % 3;
	desk->pass_num++;
	return 0;
	
}

int cmp(const void * a, const void * b){
	return (((Passanger*)a)->arrival_time -((Passanger*)b)->arrival_time);
}

Passanger * sort_passangers(int *pass_num){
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
		scanf("%s", curr.id);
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



int vmake_struct(MyQueue **airport){
	int num = 0;
	int input_check;
	printf("Input the number of desks: \n");
	input_check = check_int(&num);
	if (input_check == 3){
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
	if(!(*airport)){
		printf("error\n");
		return 1;
	}
	(*airport)->desk_num = num;
	(*airport)->desks = calloc(num, sizeof(Desk));
	if(!(*airport)->desks){
		free(*airport);
		printf("error\n");
		return 1;
	}
	for (int i = 0; i< num; i++){
		(*airport)->desks[i].pass_num = 0;
		(*airport)->desks[i].queue = calloc(3, sizeof(Passanger));
		if (!(*airport)->desks[i].queue){
			printf("error\n");
			return 1;
		}
		(*airport)->desks[i].head = 0;
		(*airport)->desks[i].tail = 0;
	}
	return 0;
}


int vpop_queue(Desk *desk){
	if (desk->pass_num == 0){
		printf("This queue is empty.\n");
		return 1;
	}
	desk->head = (desk->head + 1)%3;
	desk->pass_num--;
	return 0;
}

int smallest_queue(Desk *desks, int desk_num){
	int min_index = 0;
	for (int i = 0; i < desk_num; i++){
		if (desks[i].pass_num < desks[min_index].pass_num){
			min_index = i;
		}
	}
	return min_index;
}

void process(MyQueue * airport, Passanger * passangers, int pass_num){
	int curr_time = 0;
	int curr_pass = 0;
	while (curr_pass < pass_num || curr_time <= passangers[curr_pass-1].arrival_time + passangers[curr_pass-1].service_time){

		for (int i = 0; i < airport->desk_num; i++){
			Desk *desk = &airport->desks[i];
			while(1){
				if (desk->pass_num > 0 && desk->queue[desk->head].arrival_time + desk->queue[desk->head].service_time <= curr_time){
					vpop_queue(&airport->desks[i]);
				}
				else{
					break;
				}	
			}
		}
		while (curr_pass < pass_num && passangers[curr_pass].arrival_time == curr_time){
			int min_index = smallest_queue(airport->desks, airport->desk_num);
			vpush_queue(&airport->desks[min_index], passangers[curr_pass]);
			curr_pass++;
		}
		printf("Time: %d \n", curr_time);
		for(int j = 0; j < airport->desk_num; j++){
			printf("№%d\n", j + 1);
			Desk *desk = &airport->desks[j];
			for(int k = 0; k < desk->pass_num; k ++){
				int ind = (desk->head + k)%3;
				Passanger pass = desk->queue[ind];
				printf("%s/%d/%d\n", pass.id, pass.arrival_time, pass.service_time);
			}
		}
		curr_time++;
	}
}

void vfree_struct(MyQueue *airport){
	int num = airport->desk_num;
	for (int i = 0; i < num; i++){
		free(airport->desks[i].queue);
	}
	free(airport->desks);
	free(airport);
}


int main(){
	MyQueue *airport = NULL;
	if (vmake_struct(&airport) != 0){
		printf("error\n");
		return 1;
	}
	int pass_num = 0;
	Passanger *passangers = sort_passangers(&pass_num);
	if (passangers != NULL){
		process(airport, passangers, pass_num);
		free(passangers);
	}
	vfree_struct(airport);
	return 0;
}


