#ifndef QUEUE_H
#define QUEUE_H

#include <stddef.h>

typedef struct Passanger{
	char id[3];
	int arrival_time;
	int service_time;
} Passanger;

typedef struct Item{
	Passanger pass;
	struct Item *next;	
} Item;

typedef struct List{
	int pass_num;
	Item *head;
	Item *tail;	
} List;

struct MyQueue;

typedef struct MyQueue MyQueue;

typedef struct Desk{
	int pass_num;
	Passanger *queue;
	int head;
	int tail;
}Desk;

int vpush_queue(Desk *desk, Passanger passanger);
int vmake_struct(MyQueue **airport);
int vpop_queue(Desk *desk);
void vfree_struct(MyQueue *airport);
int lpush_queue(List *desk, Passanger passanger);
int lmake_struct(MyQueue **airport);
void lfree_struct(MyQueue *airport);
int lpop_queue(List *desk);
#endif
