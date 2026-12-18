#ifndef SIMULATOR_H
#define SIMULATOR_H
#include "train_list.h"
#include "platform.h"
#include "graph.h"
void run_simulation(TrainList *trains, PlatformManager *platforms, const Graph *graph);
#endif
