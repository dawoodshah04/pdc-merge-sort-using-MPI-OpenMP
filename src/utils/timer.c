#include <stdio.h>
#include <time.h>

static clock_t start_time;
static clock_t end_time;

void start_timer() {
    start_time = clock();
}

void stop_timer() {
    end_time = clock();
}

double get_elapsed_time() {
    return ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
}