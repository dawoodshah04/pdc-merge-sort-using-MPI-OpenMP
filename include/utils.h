#ifndef UTILS_H
#define UTILS_H

#include <time.h>

// Function to start the timer
static inline void start_timer(clock_t *start) {
    *start = clock();
}

// Function to stop the timer and return elapsed time in seconds
static inline double stop_timer(clock_t start) {
    return (double)(clock() - start) / CLOCKS_PER_SEC;
}

// Additional utility functions can be declared here

#endif // UTILS_H