#ifndef STRUCTURES_H
#define STRUCTURES_H
#include "common.h"
typedef struct { Train *items[MAX_TRAINS]; int head, count; } Queue;
void queue_push(Queue *q, Train *t);
Train *queue_pop(Queue *q);
typedef struct { Train *items[MAX_TRAINS]; int count; } PriorityQueue;
void pq_push(PriorityQueue *q, Train *t);
Train *pq_pop(PriorityQueue *q);
typedef enum { EVENT_RELEASE, EVENT_DEPARTURE, EVENT_ARRIVAL } EventType;
typedef struct { int time; EventType type; Train *train; } Event;
typedef struct { Event items[MAX_TRAINS*3]; int count; } EventHeap;
void event_push(EventHeap *h, Event e);
Event event_pop(EventHeap *h);
#endif
