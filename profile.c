#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>

#include "timer/timer.h"
#include "filesystem/filesystem.h"

void profile_vector() {
    printf("profile vector\n");
    printf("test [itterations] | average (ns) | max (ns) | min (ns)\n");

    // bringup
    Vector_t * v = vector_init(sizeof(void *));
    void * data = NULL;
    const uint32_t itterations = 100000;

    // profiling
    profile("vector push back", vector_push_back(v, &data), itterations);

    vector_clear(v);
    for (uint32_t i = 0; i < itterations; i++) { vector_push_back(v, &data); }
    profile("vector pop front", vector_pop_front(v, &data), itterations);

    vector_clear(v);
    for (uint32_t i = 0; i < itterations; i++) { vector_push_back(v, &data); }
    profile("vector pop back", vector_pop_back(v, &data), itterations);

    vector_clear(v);
    for (uint32_t i = 0; i < itterations; i++) { vector_push_back(v, &data); }
    profile("vector at", vector_at(v, 10), itterations);

    // teardown
    vector_destroy(v);
}


void profile_filesystem() {
    printf("profile filesystem\n");

}

int main () {
    printf("profile filesystem\n");

    profile_vector();
    profile_filesystem();
}