#include <assert.h>
#include <stdio.h>
#include "scheduler.h"
#include "simulator.h"

static Train *add(TrainList *l,int id,const char *a,const char *b,int pr){
    Train *t=train_create(id,"Route test",a,b,480,510,pr);
    assert(t&&train_list_add(l,t));return t;
}
static void rejected(const Train *t,const PlatformManager *p){
    assert(t->status==TRAIN_CANCELLED&&t->platform_id==-1);
    assert(t->actual_arrival==-1&&t->actual_departure==-1);
    for(int i=0;i<MAX_TRAINS;i++)assert(!p->bookings[i].active||p->bookings[i].train_id!=t->id);
}
int main(void){
    Graph g;graph_init(&g);TrainList l;train_list_init(&l);PlatformManager p;
    assert(graph_add_station(&g,"Jaipur"));assert(graph_add_station(&g,"Delhi"));
    assert(graph_add_station(&g,"Kota"));assert(graph_add_station(&g,"Ajmer"));
    assert(graph_add_route(&g,0,1));assert(graph_add_route(&g,0,2));assert(graph_add_route(&g,2,1));
    Train *open=add(&l,1," jaipur ","DELHI",2),*emergency=add(&l,2,"Delhi","Jaipur",4);
    Train *missing=add(&l,3,"Jaipur","Ajmer",3),*unknown=add(&l,4,"Jaipur","Unknown",2);
    Train *invalid=add(&l,5,"Bad@Name","Delhi",2),*same=add(&l,6,"Jaipur","Jaipur",2);
    Train *other=add(&l,7,"Jaipur","Kota",1);
    for(int policy=SCHED_FCFS;policy<=SCHED_PRIORITY;policy++){
        Metrics m=schedule_run(&l,&p,(SchedulingPolicy)policy,0,&g);
        assert(m.completed==3&&m.missing_routes==4&&m.blocked_routes==0&&p.booking_count==3);
        assert(open->status==TRAIN_DEPARTED&&emergency->status==TRAIN_DEPARTED);
        rejected(missing,&p);rejected(unknown,&p);rejected(invalid,&p);rejected(same,&p);
        assert(graph_block_route(&g,0,1,1));
        int path[GRAPH_MAX_STATIONS];assert(graph_bfs(&g,0,1,path)==3);
        m=schedule_run(&l,&p,(SchedulingPolicy)policy,0,&g);
        assert(m.completed==1&&m.blocked_routes==2&&m.missing_routes==4&&p.booking_count==1);
        rejected(open,&p);rejected(emergency,&p);assert(other->status==TRAIN_DEPARTED);
        assert(apply_train_delay(emergency,15));
        m=schedule_run(&l,&p,(SchedulingPolicy)policy,0,&g);
        assert(m.completed==1&&m.blocked_routes==2);rejected(emergency,&p);
        assert(graph_block_route(&g,1,0,0));
        m=schedule_run(&l,&p,(SchedulingPolicy)policy,0,&g);
        assert(m.completed==3&&m.blocked_routes==0&&emergency->actual_arrival==480+emergency->delay_minutes);
        assert(graph_remove_route(&g,0,1));
        m=schedule_run(&l,&p,(SchedulingPolicy)policy,0,&g);
        assert(m.completed==1&&m.missing_routes==6&&m.blocked_routes==0);rejected(open,&p);rejected(emergency,&p);
        assert(graph_add_route(&g,1,0));
    }
    Metrics m=schedule_run(&l,&p,SCHED_FCFS,0,NULL);
    assert(m.completed==0&&m.missing_routes==7&&p.booking_count==0);
    for(Train *t=l.head;t;t=t->next)rejected(t,&p);
    assert(graph_route_status(&g,NULL,"Delhi")==ROUTE_MISSING);
    assert(graph_route_status(&g,"Jaipur",NULL)==ROUTE_MISSING);
    /* Import must not silently reopen a blocked route. */
    assert(graph_block_route(&g,0,1,1));graph_import(&g,&l);
    assert(graph_route_status(&g,"Delhi","Jaipur")==ROUTE_BLOCKED);
    run_simulation(&l,&p,&g);rejected(open,&p);rejected(emergency,&p);
    graph_free(&g);train_list_free(&l);
    puts("All route scheduler integration assertions passed.");return 0;
}
