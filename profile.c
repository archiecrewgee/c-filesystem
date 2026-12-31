#include <stdio.h>
#include <stdbool.h>

#include "timer/timer.h"
#include "filesystem/filesystem.h"

int main () {
    printf("profile filesystem\n");

    
    printf("vector\n");
    Vector_t * v = vector_init(sizeof(uint16_t));

    uint16_t num_a = 1u, num_b = 2u, num_c = 3u, num_d = 4u, num_e = 45u;
    vector_print(v);
    vector_push_back(v, &num_a);
    vector_print(v);
    vector_push_back(v, &num_b);
    vector_print(v);
    vector_push_back(v, &num_c);
    vector_print(v);
    vector_push_back(v, &num_d);
    vector_print(v);    
    vector_push_back(v, &num_e);
    vector_print(v);   
     
    vector_destroy(v);


    printf("filesystem\n");
    static uint8_t memory[1024] = { 0 };
    Filesystem_t * fs = filesystem_init(memory, sizeof(memory));
    filesystem_print(fs);

    filesystem_mkdir(fs, "apple");
    filesystem_mkdir(fs, "apple");
    filesystem_mkdir(fs, "pear");
    filesystem_mkdir(fs, "apple/car");

    char file_text[] = "hola amigos";
    filesystem_add(fs, "test.txt", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "bannana/test.txt", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "bannana/fuck/me/tast.txt", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "bannana/test.txt", file_text, sizeof(file_text));
    filesystem_print(fs);

    FilesystemFile_t * file = malloc(sizeof(*file));
    bool exists = false; 
    exists = filesystem_get(fs, file, "test.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);

    exists = filesystem_get(fs, file, "this doesnt exist");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);

    exists = filesystem_get(fs, file, "bannana/test.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    
    filesystem_destroy(fs);

}