#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include "scheduler.h"
#include "structures.h"
#include "io.h"
#include "graph.h"
static Train *add(TrainList *l,int id,int a,int d,int priority){Train *t=train_create(id,"Test","Jaipur","Delhi",a,d,priority);assert(t&&train_list_add(l,t));return t;}
static void check_bookings(PlatformManager *p,int count){assert(p->booking_count==count);for(int i=0;i<MAX_TRAINS;i++)for(int j=i+1;j<MAX_TRAINS;j++){Booking a=p->bookings[i],b=p->bookings[j];if(a.active&&b.active&&a.platform_id==b.platform_id)assert(a.end<=b.start||b.end<=a.start);}}
int main(void){Graph network;graph_init(&network);assert(graph_add_station(&network,"Jaipur"));assert(graph_add_station(&network,"Delhi"));assert(graph_add_route(&network,0,1));TrainList l;PlatformManager p;train_list_init(&l);Train *a=add(&l,1,480,510,1),*b=add(&l,102,480,510,2);assert(train_list_find(&l,102)==b);assert(train_list_remove(&l,1));assert(train_list_find(&l,102)==b);assert(!train_list_find(&l,1));(void)a;train_list_free(&l);
for(int i=1;i<=12;i++)add(&l,i,480,510,i==12?4:i==11?3:1);
Metrics f=schedule_run(&l,&p,SCHED_FCFS,0,&network);assert(f.completed==12&&f.total_wait==70&&f.emergency_wait==0);assert(train_list_find(&l,11)->actual_arrival==515);check_bookings(&p,12);
Metrics q=schedule_run(&l,&p,SCHED_PRIORITY,0,&network);assert(q.completed==12&&q.total_wait==70&&q.emergency_wait==0);assert(train_list_find(&l,11)->actual_arrival==480);check_bookings(&p,12);
assert(apply_train_delay(train_list_find(&l,12),60));assert(!apply_train_delay(train_list_find(&l,12),-1));q=schedule_run(&l,&p,SCHED_PRIORITY,0,&network);assert(q.completed==12&&train_list_find(&l,12)->actual_arrival>=540);check_bookings(&p,12);
assert(save_trains(&l,"data/test_roundtrip.txt"));TrainList copy;train_list_init(&copy);assert(load_trains(&copy,"data/test_roundtrip.txt")==12);assert(train_list_find(&copy,12)->delay_minutes==60);assert(load_trains(&copy,"data/test_roundtrip.txt")==0);remove("data/test_roundtrip.txt");train_list_free(&copy);train_list_free(&l);
for(int i=1;i<=50;i++){add(&l,i,1430,1450,1+i%4);}Train *extra=train_create(51,"Extra","A","B",0,10,1);assert(extra&&!train_list_add(&l,extra));free(extra);q=schedule_run(&l,&p,SCHED_PRIORITY,0,&network);assert(q.completed==50&&q.max_wait==100);check_bookings(&p,50);f=schedule_run(&l,&p,SCHED_FCFS,0,&network);assert(f.completed==50&&f.max_wait==100);check_bookings(&p,50);Graph g;graph_init(&g);graph_import(&g,&l);assert(g.count==2);graph_free(&g);train_list_free(&l);assert(schedule_run(&l,&p,SCHED_FCFS,0,&network).completed==0);graph_free(&network);puts("All automated assertions passed.");return 0;}
