#include "simulator.h"
#include "scheduler.h"
void run_simulation(TrainList *trains,PlatformManager *platforms,const Graph *graph){metrics_print(schedule_run(trains,platforms,SCHED_FCFS,1,graph));}
