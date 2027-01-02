#ifndef _TIMER_H_
#define _TIMER_H_

#include <time.h>
#include <stdint.h>
#include <stdlib.h>

#define profile(name, operation, itterations) \
do { \
    if (itterations < 1) break; \
    double * time = calloc(itterations, sizeof(*time)); \
    Timer_t * T = timer_init(); \
    for (size_t i = 0; i < itterations; i++) { \
        timer_start(T); \
        operation; \
        timer_stop(T); \
        time[i] = timer_elapsed_ns(T); \
    } \
    double max = *time, min = *time; \
    double sum = 0.0; \
    for (size_t i = 1; i < itterations; i++) { \
        sum += time[i]; \
        if (time[i] < min) min = time[i]; \
        if (time[i] > max) max = time[i]; \
    } \
    free(time); \
    timer_destroy(T); \
    printf("| %s | %u | %.3f | %.3f | %.3f |\n", name, itterations, sum / itterations, max, min); \
} while (false);

typedef struct {
    struct timespec start;
    struct timespec end;
} Timer_t;

static inline Timer_t * timer_init() {
    return (Timer_t *) calloc(1u, sizeof(Timer_t));
}
static inline void timer_destroy(Timer_t * t) {
    free(t);
}

static inline void timer_start(Timer_t *timer) {
    clock_gettime(CLOCK_MONOTONIC, &timer->start);
}

static inline void timer_stop(Timer_t *timer) {
    clock_gettime(CLOCK_MONOTONIC, &timer->end);
}
static inline double timer_elapsed_ns(const Timer_t *timer) {
    int64_t seconds = timer->end.tv_sec - timer->start.tv_sec;
    int64_t nanoseconds = timer->end.tv_nsec - timer->start.tv_nsec;

    return (double)seconds * 1e9 + (double)nanoseconds;
}



#endif