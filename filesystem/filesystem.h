#ifndef _FILESYSTEM_H_
#define _FILESYSTEM_H_

#include <stdlib.h>
#include <stdint.h>

#include "vector.h"

typedef struct {
    char * name;
    size_t offset;
    size_t size;

    Vector_t * children;
} FilesystemNode_t;

typedef struct {
    uint8_t * src;
    size_t size;
} FilesystemFile_t;

typedef struct  {
    FilesystemNode_t * root;
    size_t size;
    void * storage;
} Filesystem_t;

/**
 * @brief Initialises filesystem
 * 
 * @param memory location of file memory
 * @param size size of the file memory
 * @return Filesystem_t* pointer to the filesystem object
 */
Filesystem_t * filesystem_init(void * memory, size_t size); 

/**
 * @brief Destroys the filesystem and frees all memory allocated during usage (excludes file memory)
 * 
 * @param fs pointer to filesystem object
 */
void filesystem_destroy(Filesystem_t * fs);


void filesystem_print(Filesystem_t * fs);

FilesystemNode_t * filesystem_mkdir(Filesystem_t * fs, char * dir);
void * filesystem_add(Filesystem_t * fs, char * file, uint8_t * src, size_t src_size);
bool filesystem_get(Filesystem_t * fs, FilesystemFile_t * dst, char * path);
bool filesystem_find_file(Filesystem_t * fs, FilesystemFile_t * dst, char * file);
bool filesystem_find_dir(Filesystem_t * fs, FilesystemFile_t * dst, char * dir);


#endif