#include <stdio.h>
#include "common.h"

int time_to_minutes(int hour, int minute) {
    if (hour < 0 || hour > 23 || minute < 0 || minute > 59) return -1;
    return hour * 60 + minute;
}

void print_time(int minutes) {
    if (minutes < 0) { printf("--:--"); return; }
    if (minutes >= 1440) printf("D+%d ", minutes / 1440);
    minutes %= 1440;
    printf("%02d:%02d", minutes / 60, minutes % 60);
}
