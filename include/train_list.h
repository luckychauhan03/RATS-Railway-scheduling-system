#ifndef TRAIN_LIST_H
#define TRAIN_LIST_H
#include "common.h"

typedef struct {
    Train *head;
    Train *tail;
    int count;
    Train *index[101];
} TrainList;

void train_list_init(TrainList *list);
Train *train_create(int id, const char *name, const char *origin,
                    const char *destination, int arrival, int departure,
                    int priority);
int train_list_add(TrainList *list, Train *train);
Train *train_list_find(TrainList *list, int id);
int train_list_remove(TrainList *list, int id);
void train_list_print(const TrainList *list);
void train_list_free(TrainList *list);

#endif
