#include "filesystem.h"

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <string.h>

/* private function declaration */
static FilesystemNode_t * filesystem_node_find_child(FilesystemNode_t * node, char * name);
static void filesystem_node_print(FilesystemNode_t * node, uint32_t depth);
static FilesystemNode_t * filesystem_node_init(char * name, size_t offset, size_t size, bool file);
static void filesystem_node_destroy(FilesystemNode_t * node);
static FilesystemNode_t * filesystem_node_file_add(FilesystemNode_t * node, char * name, size_t offset, size_t size);
static FilesystemNode_t * filesystem_node_dir_add(FilesystemNode_t * node, char * name);
static void split_path(Vector_t * dst, char * path);    // todo integrated into file and dir add functions
static void filesystem_node_lst_files(FilesystemNode_t * node, Vector_t * dst);
static bool compare_offset_ascending(void * l, void * r);
static bool is_file(FilesystemNode_t * node);
static bool is_dir(FilesystemNode_t * node);
static size_t string_len(char * string);
static uint64_t hash_djb2(char * string);
static bool node_is_named(FilesystemNode_t * node, char * name);

/* public function definition */
Filesystem_t * filesystem_init(void * memory, size_t size) {
    Filesystem_t * fs = malloc(sizeof(*fs));
    if (!fs) return NULL;

    fs->root = filesystem_node_dir_add(NULL, "/");
    fs->storage = memory;
    fs->size = size;

    return fs;
}

void filesystem_destroy(Filesystem_t * fs) {
    if (!fs) return;
    if (fs->root) filesystem_node_destroy(fs->root);
    free(fs);
}

void filesystem_print(Filesystem_t * fs) {
    if (!fs) {
        printf("filesystem is NULL\n");
        return;
    }
    printf("filesystem:\n\tstorage: %u\n", fs->size);
    filesystem_node_print(fs->root, 0);
}


FilesystemNode_t * filesystem_mkdir(Filesystem_t * fs, char * dir) {
    if (!fs || !dir) return NULL;
    
    // itterate through and split up dir string by '/'
    FilesystemNode_t * active_parent = fs->root;
    Vector_t * v = vector_init(sizeof(char));
    char * c = dir;
    do {
        if (*c != '/' && *c != '\0') {
            vector_push_back(v, c);
        } else {
            vector_push_back(v, "\0");

            // check if child exists
            FilesystemNode_t * child = filesystem_node_find_child(active_parent, v->data);

            // if child doesnt exist, add node (dir). Otherwise, update active parent to node 
            if (child) {
                active_parent = child;
            } else {
                active_parent = filesystem_node_dir_add(active_parent, v->data);
            }

            vector_clear(v);
        }

        c++;
    } while (*(c-1) != '\0');

    vector_destroy(v);

    return active_parent;   
}

void * filesystem_add(Filesystem_t * fs, char * file, uint8_t * src, size_t size) {
    // first: can it fit and where?
    // get all files
    Vector_t * files = vector_init(sizeof(FilesystemNode_t *));
    filesystem_node_lst_files(fs->root, files);

    // order by offset - naive implementation
    // enforcing pages (e.g. 1024B) would allow 'small' binary array tracking full and empty memory locations
    // this is SIZE / 8 for byte page size 
    // implementation would avoid file search and ordering operations per file added
    // current implementation: get files -> order files by offset -> find space in between -> if fits: insert file
    vector_bubble_sort(files, compare_offset_ascending);

    FilesystemNode_t ** fl = NULL;
    FilesystemNode_t ** fr = NULL;
    size_t i = 0;
    size_t offset = 0u, start = 0u, end = 0u, diff = 0u;
    bool memory_available = false;
    do {
        // NULL when doesn't exist
        fl = (FilesystemNode_t **) vector_at(files, i); 
        fr = (FilesystemNode_t **) vector_at(files, i + 1u);

        start = fl ? (*fl)->offset + (*fl)->size : 0u;
        end   = fr ? (*fr)->offset : fs->size;

        diff = end - start;

        if (diff >= size) {
            offset = start;
            memory_available = true;
            break;
        }

        i++;
    } while(fl);

    // failure state: no memory available
    if (!memory_available) {
        printf("no memory available\n");
        vector_destroy(files);
        return NULL;
    }

    // now figure out where the file goes in filesystem tree
    // isolate file and directory names in path
    Vector_t * dir_name = vector_init(sizeof(char));
    Vector_t * file_name = vector_init(sizeof(char));
    char * c = &file[string_len(file) - 1];
    size_t break_end_offset = 0u; 
    while (c != file) {
        if (*c == '/') {
            break_end_offset = c - file; 
            break;
        }

        c--;
    }

    if (break_end_offset) {
        size_t dir_name_size = break_end_offset; 
        for (size_t i = 0; i < dir_name_size; i++) {
            vector_push_back(dir_name, &file[i]);
        }
        char end_char = '\0';
        vector_push_back(dir_name, &end_char);
    }
    
    for (size_t i = break_end_offset ? break_end_offset + 1 : 0u; i < string_len(file); i++) {
        vector_push_back(file_name, &file[i]);
    }
    

    // add directory to tree
    FilesystemNode_t * parent = fs->root;
    if (dir_name->len) {
        parent = filesystem_mkdir(fs, dir_name->data);
    } 

    // stop repeated file names 
    if (filesystem_node_find_child(parent, file_name->data)) {
        // printf("%s already exists at dir %s\n", file_name->data, dir_name->data);
    } else {
        // add file to tree
        filesystem_node_file_add(parent, file_name->data, offset, size);
        
        // copy data to memory
        memcpy(fs->storage + offset, src, size);
    }

    vector_destroy(file_name);
    vector_destroy(dir_name);
    vector_destroy(files);

    return fs->storage + offset;
}

bool filesystem_get(Filesystem_t * fs, FilesystemFile_t * dst, char * path) { 
    Vector_t * path_split = vector_init(sizeof(char));
    split_path(path_split, path); 

    FilesystemNode_t * active = fs->root;
    size_t next = 0u;
    while (active && next < path_split->len) {
        active = filesystem_node_find_child(active, &path_split->data[next]);
        next += string_len(&path_split->data[next]);
    }

    if (!active || is_dir(active)) {
        active = NULL;
        printf("Path does not exist or is not a file: %s\n", path);
    } else {
        dst->src = fs->storage + active->offset;
        dst->size = active->size;
    }

    vector_destroy(path_split);
    return active ? true : false;
}

bool filesystem_find_file(Filesystem_t * fs, FilesystemFile_t * dst, char * file) {
    if (!file || !dst || !fs) return false;

    // perform bfs to find first instance of file name
    Vector_t * next = vector_init(sizeof(FilesystemNode_t *));
    FilesystemNode_t * node = NULL;
    vector_push_back(next, &fs->root);
    while (next->len != 0) {
        vector_pop_front(next, &node);
        if (is_file(node)){
            if (node_is_named(node, file)) break;
        } else {
            for (size_t i = 0; i < node->children->len; i++) {
                vector_push_back(next, vector_at(node->children, i));
            }
        }
        node = NULL;
    }
    vector_destroy(next);

    if (!node) return false;

    dst->src = fs->storage + node->offset;
    dst->size = node->size;
    
    return true;
}

bool filesystem_find_dir(Filesystem_t * fs, FilesystemNode_t * dst, char * dir) { 
    if (!dir || !dst || !fs) return false;

    // perform bfs to find first instance of directory name
    Vector_t * next = vector_init(sizeof(FilesystemNode_t *));
    FilesystemNode_t * node = NULL;
    vector_push_back(next, &fs->root);
    while (next->len != 0) {
        vector_pop_front(next, &node);
        if (is_dir(node)) {
            if (node_is_named(node, dir)) break;

            for (size_t i = 0; i < node->children->len; i++) {
                vector_push_back(next, vector_at(node->children, i));
            }
        }
        node = NULL;
    }
    vector_destroy(next);

    if (!node) return false;

    memcpy(dst, node, sizeof(*node));
    
    return true;
}

/* private function definition */
static bool compare_offset_ascending(void * l, void * r) {
    return (*((FilesystemNode_t **) l))->offset > (*((FilesystemNode_t **) r))->offset;
}

static FilesystemNode_t * filesystem_node_file_add(FilesystemNode_t * node, char * name, size_t offset, size_t size) {
    // no hanging file may exist
    // no children of files may exist
    if (!node || is_file(node)) return NULL;

    // create file node
    FilesystemNode_t * file = filesystem_node_init(name, offset, size, true);
    if (!file) return NULL;

    // add file to parent directory
    vector_push_back(node->children, &file);

    return file;
}

static FilesystemNode_t * filesystem_node_dir_add(FilesystemNode_t * node, char * name) {
    FilesystemNode_t * dir = filesystem_node_init(name, 0u, 0u, false);
    if (!dir) return NULL;

    // if node == NULL then dir is root
    if (node) {
        if (!vector_push_back(node->children, &dir)) 
            return NULL;
    }

    return dir;
}

static FilesystemNode_t * filesystem_node_init(char * name, size_t offset, size_t size, bool file) {
    if (!name) return NULL;
    
    size_t name_len = string_len(name);

    FilesystemNode_t * node = malloc(sizeof(*node));
    if (!node) return NULL;
    
    node->name = calloc(1, name_len);
    if (!node->name) {
        free(node);
        return NULL;
    }
    
    memcpy(node->name, name, name_len);
    node->key = hash_djb2(name);
    node->offset = offset;
    node->size = size;
    if (file) {
        node->children = NULL; // no children is used to indicate node is file
    } else {
        node->children = vector_init(sizeof(node));   // each element is ptr to filesystem node
        if (!node->children) {
            free(node->name);
            free(node);
            return NULL;
        }
    }

    return node;
}

static void filesystem_node_lst_files(FilesystemNode_t * node, Vector_t * dst) {
    // recursively find all files - DFS for simplicity of code and one array realloc-ing
    if (!node) return;

    if (is_file(node)) {
        vector_push_back(dst, &node);
        return;
    }
    
    // node is dir so search all children
    for (size_t i = 0; i < node->children->len; i++) {
        FilesystemNode_t * child = *((FilesystemNode_t **) vector_at(node->children, i));
        filesystem_node_lst_files(child, dst);
    }

    return;
}

static bool is_file(FilesystemNode_t * node) {
    return node->children == NULL;
}

static bool is_dir(FilesystemNode_t * node) {
    return !is_file(node);
}

static void filesystem_node_print(FilesystemNode_t * node, uint32_t depth) {
    if (!node) return;
    
    for (uint32_t i = 0; i < depth; i++) printf("\t");
    if (is_dir(node)) {
        printf("%s [%u]\n", node->name, node->children->len);
        for (size_t i = 0; i < node->children->len; i++) {
            FilesystemNode_t * child =  *((FilesystemNode_t **) vector_at(node->children, i));
            filesystem_node_print(child, depth + 1);
        }
    } else {
        printf("%s [%u + %u]\n", node->name, node->offset, node->size);
    }
}

static void filesystem_node_destroy(FilesystemNode_t * node) {
    // destroy in inverse order (children first)
    // add nodes to vector bredth first
    Vector_t * explored = vector_init(sizeof(node));
    Vector_t * next = vector_init(sizeof(node));

    // visit node
    vector_push_back(next, &node);
    FilesystemNode_t * n = NULL;
    while (next->len != 0u) {
        vector_pop_front(next, &n);
        vector_push_back(explored, &n);
        
        // add children to queue
        if (n->children) {
            for (size_t i = 0u; i < n->children->len; i++) {
                vector_push_back(next, vector_at(n->children, i));
            }
        }
    }

    // free pointers from back
    for (size_t i = explored->len - 1; i != SIZE_MAX; i--) {
        FilesystemNode_t * n = *((FilesystemNode_t **) vector_at(explored, i)); 
        vector_destroy(n->children);    // sanity check of whether arg is null in `vector_destroy`
        free(n->name);
        free(n);
    }

    vector_destroy(explored);
    vector_destroy(next);
}

static size_t string_len(char * string) {
    if (!string) return 0u;

    size_t len = 0;
    while(string[len++] != '\0') { ; }

    return len;
}

static FilesystemNode_t * filesystem_node_find_child(FilesystemNode_t * node, char * name) {
    for (size_t i = 0; i < node->children->len; i++) {
        FilesystemNode_t * child = *((FilesystemNode_t **) vector_at(node->children, i));
        if (node_is_named(child, name)) {
            return child;
        }
    }
    return NULL;
}

static void split_path(Vector_t * dst, char * path) {
    if (!dst || !path) return;

    char line_end = '\0';
    for (char * c = path; c != path + string_len(path); c++) {
        if (*c == '/' || *c == '\0') {
            vector_push_back(dst, &line_end);
        } else {
            vector_push_back(dst, c);
        }
    }
}

static uint64_t hash_djb2(char * string) {
    uint64_t hash = 5381;
    char * c = string;
    while (*c) {
        hash = ((hash << 5) + hash) + *c;
        c++;
    }
    return hash;
}


static bool node_is_named(FilesystemNode_t * node, char * name) {
    if (node->key == hash_djb2(name)) {
        if (!strcmp(node->name, name)) {
            return true;
        }
    }
    return false;
}