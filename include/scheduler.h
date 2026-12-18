#ifndef SCHEDULER_H
#define SCHEDULER_H
#include "train_list.h"
#include "platform.h"
#include "graph.h"
typedef enum { SCHED_FCFS=1, SCHED_PRIORITY=2 } SchedulingPolicy;
typedef struct { int completed, total_wait, max_wait, total_delay, emergency_wait, emergencies, occupied, horizon, conflicts, reassignments, missing_routes, blocked_routes; } Metrics;
Metrics schedule_run(TrainList *list, PlatformManager *platforms, SchedulingPolicy policy, int verbose, const Graph *graph);
int apply_train_delay(Train *t,int delay);
void metrics_print(Metrics m);
void compare_policies(TrainList *list, const Graph *graph);
#endif
