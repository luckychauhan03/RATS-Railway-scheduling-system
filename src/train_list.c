#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "train_list.h"

void train_list_init(TrainList *list) {
    list->head = list->tail = NULL;
    list->count = 0;
    memset(list->index, 0, sizeof list->index);
}

Train *train_create(int id, const char *name, const char *origin,
                    const char *destination, int arrival, int departure,
                    int priority) {
    if (id <= 0 || arrival < 0 || arrival >= 1440 || departure <= arrival || departure > 2880 || priority < 1 || priority > 4 || !*name || !*origin || !*destination || strchr(name, '|') || strchr(origin, '|') || strchr(destination, '|')) return NULL;
    Train *t = (Train *)calloc(1, sizeof(Train));
    if (!t) return NULL;
    t->id = id;
    snprintf(t->name, NAME_LEN, "%s", name);
    snprintf(t->origin, ROUTE_LEN, "%s", origin);
    snprintf(t->destination, ROUTE_LEN, "%s", destination);
    t->scheduled_arrival = t->actual_arrival = arrival;
    t->scheduled_departure = t->actual_departure = departure;
    t->priority = priority;
    t->platform_id = -1;
    t->waiting_since = arrival;
    t->status = TRAIN_WAITING;
    return t;
}

int train_list_add(TrainList *list, Train *train) {
    if (!list || !train || list->count >= MAX_TRAINS || train_list_find(list, train->id))
        return 0;
    train->prev = list->tail;
    train->next = NULL;
    if (list->tail) list->tail->next = train;
    else list->head = train;
    list->tail = train;
    list->count++;
    unsigned slot = (unsigned)train->id % 101;
    while (list->index[slot]) slot = (slot + 1) % 101;
    list->index[slot] = train;
    return 1;
}

Train *train_list_find(TrainList *list, int id) {
    if (!list || id <= 0) return NULL;
    unsigned slot = (unsigned)id % 101;
    for (int i = 0; i < 101 && list->index[slot]; i++, slot = (slot+1)%101)
        if (list->index[slot]->id == id) return list->index[slot];
    return NULL;
}

int train_list_remove(TrainList *list, int id) {
    Train *t = train_list_find(list, id);
    if (!t) return 0;
    if (t->prev) t->prev->next = t->next; else list->head = t->next;
    if (t->next) t->next->prev = t->prev; else list->tail = t->prev;
    free(t);
    list->count--;
    memset(list->index, 0, sizeof list->index);
    for (Train *cur = list->head; cur; cur = cur->next) {
        unsigned slot = (unsigned)cur->id % 101;
        while (list->index[slot]) slot = (slot+1)%101;
        list->index[slot] = cur;
    }
    return 1;
}

void train_list_print(const TrainList *list) {
    const Train *t;
    printf("\n%-8s %-18s %-8s %-8s %-9s %-9s %-9s %-8s\n",
           "ID", "TRAIN", "ARRIVE", "DEPART", "PRIORITY", "STATUS", "PLATFORM", "DELAY");
    for (t = list->head; t; t = t->next) {
        printf("%-8d %-18s ", t->id, t->name);
        print_time(t->actual_arrival); printf("  ");
        print_time(t->actual_departure);
        printf("  %-9s %-9s %-9d %-8d\n",
            t->priority == 4 ? "EMERGENCY" : t->priority == 3 ? "HIGH" :
            t->priority == 2 ? "NORMAL" : "LOW",
            t->status == TRAIN_WAITING ? "WAITING" :
            t->status == TRAIN_SCHEDULED ? "SCHEDULED" :
            t->status == TRAIN_ARRIVED ? "ARRIVED" :
            t->status == TRAIN_DEPARTED ? "DEPARTED" : "CANCELLED",
            t->platform_id, t->delay_minutes);
    }
}

void train_list_free(TrainList *list) {
    Train *cur = list->head;
    while (cur) {
        Train *next = cur->next;
        free(cur);
        cur = next;
    }
    train_list_init(list);
}
