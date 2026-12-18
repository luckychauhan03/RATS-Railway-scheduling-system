#ifndef PLATFORM_H
#define PLATFORM_H
#include "common.h"
#include "train_list.h"

typedef struct {
    int train_id;
    int platform_id;
    int start;
    int end; /* exclusive: departure + clearance */
    int active;
} Booking;

typedef struct {
    Platform platforms[MAX_PLATFORMS];
    Booking bookings[MAX_TRAINS];
    int booking_count;
} PlatformManager;

void platform_manager_init(PlatformManager *manager);
int platform_is_free(const PlatformManager *manager, int platform_id,
                     int start, int end);
int platform_allocate(PlatformManager *manager, int train_id,
                      int start, int departure);
void platform_release_train(PlatformManager *manager, int train_id);
void platform_print(const PlatformManager *manager);

#endif
