#ifndef IO_H
#define IO_H
#include "train_list.h"
int save_trains(const TrainList *list, const char *filename);
int load_trains(TrainList *list, const char *filename);
#endif
