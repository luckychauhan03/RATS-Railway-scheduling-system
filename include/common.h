#ifndef COMMON_H
#define COMMON_H

#define MAX_PLATFORMS 10
#define MAX_TRAINS 50
#define CLEARANCE_MINUTES 5
#define NAME_LEN 40
#define ROUTE_LEN 32

typedef enum {
    PRIORITY_LOW = 1,
    PRIORITY_NORMAL = 2,
    PRIORITY_HIGH = 3,
    PRIORITY_EMERGENCY = 4
} Priority;

typedef enum {
    TRAIN_WAITING = 0,
    TRAIN_SCHEDULED,
    TRAIN_ARRIVED,
    TRAIN_DEPARTED,
    TRAIN_CANCELLED
} TrainStatus;

typedef struct Train {
    int id;
    char name[NAME_LEN];
    char origin[ROUTE_LEN];
    char destination[ROUTE_LEN];
    int scheduled_arrival;
    int scheduled_departure;
    int actual_arrival;
    int actual_departure;
    int priority;
    int platform_id;
    int delay_minutes;
    int waiting_since;
    int reassignment_count;
    TrainStatus status;
    struct Train *next;
    struct Train *prev;
} Train;

typedef struct {
    int id;
    int available;
} Platform;

int time_to_minutes(int hour, int minute);
void print_time(int minutes);

#endif
