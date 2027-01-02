#include <stdio.h>

#include "filesystem/filesystem.h"

int main() {
    /* bringup */
    printf("filesystem\n");
    static uint8_t memory[1024] = { 0 };
    Filesystem_t * fs = filesystem_init(memory, sizeof(memory));
    filesystem_print(fs);

    /* usage */
    printf("-------- directory add function --------\n");
    filesystem_mkdir(fs, "ford");
    filesystem_mkdir(fs, "ford");   // remaing the same directory does nothing
    filesystem_mkdir(fs, "peugeot");
    filesystem_mkdir(fs, "masda/car");

    printf("-------- file add function --------\n");
    char file_text[] = "This is a test text file";
    filesystem_add(fs, "readme.txt", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "citroen/c-series.txt", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "citroen/c/c1/p-nice-speakers-yknow", file_text, sizeof(file_text));
    filesystem_print(fs);
    filesystem_add(fs, "citroen/c-series.txt", file_text, sizeof(file_text));   // cannot remake files of the same name
    filesystem_print(fs);


    printf("-------- fetch functions --------\n");
    FilesystemFile_t * file = malloc(sizeof(*file));
    FilesystemNode_t * dir = malloc(sizeof(*dir));
    bool exists = false; 

    printf("get\n");
    exists = filesystem_get(fs, file, "readme.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_get(fs, file, "citroen/c-series.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_get(fs, file, "this doesnt exist");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    
    printf("find file\n");
    exists = filesystem_find_file(fs, file, "readme.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_file(fs, file, "c-series.txt");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_file(fs, file, "p-nice-speakers-yknow");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_file(fs, file, "this doesnt exist");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    
    printf("find dir\n");
    exists = filesystem_find_dir(fs, dir, "ford");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_dir(fs, dir, "c");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_dir(fs, dir, "c1");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    exists = filesystem_find_dir(fs, dir, "this doesnt exist");
    printf("[%u] found of size %u: %s\n", exists, file->size, file->src);
    
    
    /* teardown */
    free(file);
    free(dir);
    filesystem_destroy(fs);

    return 0;
}