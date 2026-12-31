#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#include "timer/timer.h"
#include "filesystem/filesystem.h"

void profile_vector() {
    printf("profile vector\n");
    printf("test [itterations] | average (ns) | max (ns) | min (ns)\n");
    // const uint32_t itterations = 100000;
    const uint32_t itterations = 100;

    // bringup
    Vector_t * v = vector_init(sizeof(void *));
    void * data = NULL;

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
    printf("test [itterations] | average (ns) | max (ns) | min (ns)\n");
    const uint32_t itterations = 100;

    // bringup
    size_t size = 1024 * 1024;
    uint8_t * storage = calloc(size, sizeof(*storage));
    Filesystem_t * fs = filesystem_init(storage, size);

    char * files[itterations];
    Vector_t * v = vector_init(sizeof(char));
    char characters[] = { '/', '/', 'a', 'b', 'c' };
    for (uint32_t i = 0; i < itterations; i++) {
        long r = 0u;
        do  {
            r = random();
            char c = characters[r % sizeof(characters)];
            vector_push_back(v, &c);
            if (c == '/') {
                vector_push_back(v, &characters[3]);
            }
        } while (r % 10 != 0);
        vector_push_back(v, "\0");

        files[i] = malloc(v->len);
        memcpy(files[i], v->data, v->len);
        vector_clear(v);
    } 

    // profiling
    size_t i_file = 0;
    profile("filesystem mkdir", filesystem_mkdir(fs, files[i_file++]), itterations);


    // teardown
    for (size_t i; i < itterations; i++) { free(files[i]); }

    filesystem_destroy(fs);
}

int main () {
    printf("profile filesystem\n");

    profile_vector();
    profile_filesystem();
}