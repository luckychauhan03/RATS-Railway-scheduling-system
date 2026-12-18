#include "structures.h"
#include <assert.h>
void queue_push(Queue *q, Train *t) {
    assert(q->count < MAX_TRAINS);
    q->items[(q->head+q->count++)%MAX_TRAINS] = t;
}
Train *queue_pop(Queue *q) {
    if (!q->count) return 0;
    Train *t=q->items[q->head]; q->head=(q->head+1)%MAX_TRAINS; q->count--; return t;
}
static int higher(Train *a, Train *b) {
    if(a->priority!=b->priority) return a->priority>b->priority;
    if(a->waiting_since!=b->waiting_since) return a->waiting_since<b->waiting_since;
    return a->id<b->id;
}
void pq_push(PriorityQueue *q, Train *t) {
    assert(q->count<MAX_TRAINS); int i=q->count++;
    while(i && higher(t,q->items[(i-1)/2])) {q->items[i]=q->items[(i-1)/2];i=(i-1)/2;}
    q->items[i]=t;
}
Train *pq_pop(PriorityQueue *q) {
    if(!q->count)return 0;
    Train *top=q->items[0], *last=q->items[--q->count]; int i=0;
    while(2*i+1<q->count){int c=2*i+1;if(c+1<q->count&&higher(q->items[c+1],q->items[c]))c++;if(!higher(q->items[c],last))break;q->items[i]=q->items[c];i=c;}
    q->items[i]=last;return top;
}
static int earlier(Event a, Event b){
    if(a.time!=b.time)return a.time<b.time;
    if(a.type!=b.type)return a.type<b.type;
    return a.train->id<b.train->id;
}
void event_push(EventHeap *h, Event e){
    assert(h->count<MAX_TRAINS*3);int i=h->count++;
    while(i&&earlier(e,h->items[(i-1)/2])){h->items[i]=h->items[(i-1)/2];i=(i-1)/2;}h->items[i]=e;
}
Event event_pop(EventHeap *h){
    assert(h->count);Event top=h->items[0],last=h->items[--h->count];int i=0;
    while(2*i+1<h->count){int c=2*i+1;if(c+1<h->count&&earlier(h->items[c+1],h->items[c]))c++;if(!earlier(h->items[c],last))break;h->items[i]=h->items[c];i=c;}h->items[i]=last;return top;
}
