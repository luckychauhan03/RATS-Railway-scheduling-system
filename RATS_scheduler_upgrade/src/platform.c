#include <stdio.h>
#include "platform.h"

void platform_manager_init(PlatformManager *m) {
    int i;
    for (i = 0; i < MAX_PLATFORMS; i++) {
        m->platforms[i].id = i + 1;
        m->platforms[i].available = 1;
    }
    for (i = 0; i < MAX_TRAINS; i++) {
        m->bookings[i].active = 0;
        m->bookings[i].train_id = -1;
        m->bookings[i].platform_id = -1;
    }
    m->booking_count = 0;
}

/* Bookings are half-open intervals [start, end). */
int platform_is_free(const PlatformManager *m, int id, int start, int end) {
    int i;
    if (id < 1 || id > MAX_PLATFORMS || start >= end) return 0;
    if (!m->platforms[id - 1].available) return 0;

    for (i = 0; i < MAX_TRAINS; i++) {
        const Booking *b = &m->bookings[i];
        if (b->active && b->platform_id == id &&
            start < b->end && b->start < end)
            return 0;
    }
    return 1;
}

int platform_allocate(PlatformManager *m, int train_id, int start, int departure) {
    int p, i, end = departure + CLEARANCE_MINUTES;
    if (start < 0 || departure <= start) return -1;

    for (p = 1; p <= MAX_PLATFORMS; p++) {
        if (!platform_is_free(m, p, start, end)) continue;

        for (i = 0; i < MAX_TRAINS; i++) {
            if (!m->bookings[i].active) {
                m->bookings[i].train_id = train_id;
                m->bookings[i].platform_id = p;
                m->bookings[i].start = start;
                m->bookings[i].end = end;
                m->bookings[i].active = 1;
                m->booking_count++;
                return p;
            }
        }
        return -1;
    }
    return -1;
}

void platform_release_train(PlatformManager *m, int train_id) {
    int i;
    for (i = 0; i < MAX_TRAINS; i++) {
        if (m->bookings[i].active && m->bookings[i].train_id == train_id) {
            m->bookings[i].active = 0;
            if (m->booking_count > 0) m->booking_count--;
        }
    }
}

void platform_print(const PlatformManager *m) {
    int p, i, found;
    printf("\nPLATFORM BOOKINGS\n");
    for (p = 1; p <= MAX_PLATFORMS; p++) {
        found = 0;
        printf("Platform %2d: ", p);
        for (i = 0; i < MAX_TRAINS; i++) {
            const Booking *b = &m->bookings[i];
            if (b->active && b->platform_id == p) {
                printf("Train %d [", b->train_id);
                print_time(b->start);
                printf("-");
                print_time(b->end);
                printf(") ");
                found = 1;
            }
        }
        if (!found) printf("No bookings");
        printf("\n");
    }
}
