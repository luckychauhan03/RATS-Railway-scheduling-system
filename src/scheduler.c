#include <stdio.h>
#include "scheduler.h"
#include "structures.h"
/* Each run replays the complete timetable, using external delay as input. */
Metrics schedule_run(TrainList *list, PlatformManager *p, SchedulingPolicy policy, int verbose, const Graph *graph){
    EventHeap events={0}; Queue normal={0}, emergency={0}; PriorityQueue priority={0};
    Metrics m={0}; int old[MAX_TRAINS], k=0, first=-1;
    platform_manager_init(p);
    for(Train *t=list->head;t;t=t->next){
        old[k++]=t->platform_id;
        t->actual_arrival=t->scheduled_arrival+t->delay_minutes;
        t->actual_departure=t->scheduled_departure+t->delay_minutes;
        t->waiting_since=t->actual_arrival;t->platform_id=-1;t->status=TRAIN_WAITING;
        /* Reject before admission to either waiting queue; the graph is fixed during replay. */
        RouteAvailability route=graph_route_status(graph,t->origin,t->destination);
        if(route!=ROUTE_OPEN){
            t->status=TRAIN_CANCELLED;
            t->actual_arrival=t->actual_departure=-1;
            if(route==ROUTE_BLOCKED)m.blocked_routes++;else m.missing_routes++;
            if(verbose)printf("REJECTED train %d (%s -> %s): %s.\n",t->id,t->origin,t->destination,
                route==ROUTE_BLOCKED?"route blocked":"route missing or invalid");
            continue;
        }
        event_push(&events,(Event){t->actual_arrival,EVENT_ARRIVAL,t});
    }
    while(events.count){
        int now=events.items[0].time;if(first<0)first=now;
        do {
            Event e=event_pop(&events); Train *t=e.train;
            if(e.type==EVENT_RELEASE){p->platforms[t->platform_id-1].available=1;}
            else if(e.type==EVENT_DEPARTURE){t->status=TRAIN_DEPARTED;m.completed++;if(verbose){print_time(now);printf("  DEPARTURE %d P%d\n",t->id,t->platform_id);}}
            else {if(policy==SCHED_PRIORITY)pq_push(&priority,t);else if(t->priority==4)queue_push(&emergency,t);else queue_push(&normal,t);}
        }while(events.count&&events.items[0].time==now);
        while(priority.count||emergency.count||normal.count){
            int free_platform=0;
            for(int i=0;i<MAX_PLATFORMS;i++)if(p->platforms[i].available&&platform_is_free(p,i+1,now,now+1)){free_platform=1;break;}
            if(!free_platform){m.conflicts++;break;}
            Train *t=policy==SCHED_PRIORITY?pq_pop(&priority):emergency.count?queue_pop(&emergency):queue_pop(&normal);
            int dwell=t->scheduled_departure-t->scheduled_arrival;
            t->actual_arrival=now;t->actual_departure=now+dwell;
            int platform=platform_allocate(p,t->id,now,now+dwell);
            if(platform<1){ /* Capacity is bounded by MAX_TRAINS and one booking per train. */
                if(policy==SCHED_PRIORITY)pq_push(&priority,t);else if(t->priority==4)queue_push(&emergency,t);else queue_push(&normal,t);break;
            }
            t->platform_id=platform;t->status=TRAIN_ARRIVED;p->platforms[platform-1].available=0;
            int wait=now-t->waiting_since;m.total_wait+=wait;if(wait>m.max_wait)m.max_wait=wait;
            m.total_delay+=wait+t->delay_minutes;m.occupied+=dwell;
            if(t->priority==4){m.emergencies++;m.emergency_wait+=wait;}
            event_push(&events,(Event){now+dwell,EVENT_DEPARTURE,t});
            event_push(&events,(Event){now+dwell+CLEARANCE_MINUTES,EVENT_RELEASE,t});
            if(verbose){print_time(now);printf("  ARRIVAL   %d P%d (wait %d min)\n",t->id,platform,wait);}
        }
        m.horizon=now-first;
    }
    k=0;for(Train *t=list->head;t;t=t->next){if(old[k]>0&&old[k]!=t->platform_id){t->reassignment_count++;m.reassignments++;}k++;}
    return m;
}
int apply_train_delay(Train *t,int delay){if(!t||delay<=0||delay>10080||t->delay_minutes>10080-delay)return 0;t->delay_minutes+=delay;return 1;}
void metrics_print(Metrics m){
    printf("Completed: %d | Average wait: %.2f min | Max wait: %d min\n",m.completed,m.completed?(double)m.total_wait/m.completed:0,m.max_wait);
    printf("Total arrival delay: %d min | Emergency average wait: %.2f min\n",m.total_delay,m.emergencies?(double)m.emergency_wait/m.emergencies:0);
    printf("Platform utilization: %.2f%% | Blocked scheduling attempts: %d | Reassignments: %d\n",m.horizon?100.0*m.occupied/(MAX_PLATFORMS*m.horizon):0,m.conflicts,m.reassignments);
    printf("Route rejections: %d (missing/invalid: %d | blocked: %d)\n",m.missing_routes+m.blocked_routes,m.missing_routes,m.blocked_routes);
}
void compare_policies(TrainList *list, const Graph *graph){
    for(int policy=1;policy<=2;policy++){
        TrainList copy;PlatformManager p;train_list_init(&copy);
        for(Train *t=list->head;t;t=t->next){Train *c=train_create(t->id,t->name,t->origin,t->destination,t->scheduled_arrival,t->scheduled_departure,t->priority);if(!c){train_list_free(&copy);puts("Memory allocation failed.");return;}c->delay_minutes=t->delay_minutes;train_list_add(&copy,c);}
        printf("\n%s (emergency override)\n",policy==1?"FCFS":"PRIORITY");metrics_print(schedule_run(&copy,&p,(SchedulingPolicy)policy,0,graph));train_list_free(&copy);
    }
}
