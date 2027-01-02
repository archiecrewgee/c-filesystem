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
    const uint32_t itterations = 1000;

    // bringup
    size_t size = 1024 * 1024;
    uint8_t * storage = calloc(size, sizeof(*storage));
    Filesystem_t * fs = filesystem_init(storage, size);
    char test_data[] = "this is a lot of fun for everyone isn't it. I should probably vary the file size across tests.";
    char file[] = "test_file.txt";

    char * directories[itterations], * files[itterations];
    Vector_t * v = vector_init(sizeof(char));
    char characters[] = { '/', '/', 'a', 'b', 'c' };
    for (uint32_t i = 0; i < itterations; i++) {
        long r = 0u;
        do  {
            r = random();
            char c = characters[r % sizeof(characters)];
            if (c == '/') {
                vector_push_back(v, &characters[sizeof(characters) - 1]);
            }
            vector_push_back(v, &c);
        } while (r % 10 != 0);
        if (*((char *) vector_at(v, v->len - 1)) == '/') vector_push_back(v, "h");
        vector_push_back(v, "\0");

        directories[i] = malloc(v->len);
        files[i] = malloc(v->len + sizeof(file) - 2u);
        memcpy(directories[i], v->data, v->len);
        memcpy(files[i], v->data, v->len);
        memcpy(&(files[i][v->len - 2]), file, sizeof(file));
        vector_clear(v);
    } 
    vector_destroy(v);

    // profiling
    size_t i_file = 0;
    profile("filesystem mkdir", filesystem_mkdir(fs, directories[i_file++]), itterations);

    i_file = 0;
    profile("filesystem add", filesystem_add(fs, files[i_file++], test_data, sizeof(test_data)), itterations);

    i_file = 0;
    FilesystemFile_t tmp;
    profile("filesystem get", filesystem_get(fs, &tmp, files[i_file++]), itterations);

    profile("filesystem find file", filesystem_find_file(fs, &tmp, file), itterations);

    // filesystem_print(fs);

    // teardown
    for (size_t i; i < itterations; i++) { free(directories[i]); free(files[i]); }
    free(storage);
    filesystem_destroy(fs);
}

int main () {
    printf("profile filesystem\n");

    profile_vector();
    profile_filesystem();
}