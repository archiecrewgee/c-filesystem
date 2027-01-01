#ifndef _VECTOR_H_
#define _VECTOR_H_

#include <stdlib.h>
#include <stdbool.h>

typedef struct {
    void * data;
    size_t len;
    size_t data_len;
    size_t element_size;
} Vector_t;

typedef bool (*CompareFunction_t)(void * l, void * r);

Vector_t * vector_init(size_t element_size);
void vector_destroy(Vector_t * v);

void * vector_at(Vector_t * v, size_t i);
void * vector_pop(Vector_t * v, void * dst, size_t i);
void * vector_pop_front(Vector_t * v, void * dst);
void * vector_pop_back(Vector_t * v, void * dst);
void * vector_push_back(Vector_t * v, void * src);
void vector_clear(Vector_t * v);

void vector_bubble_sort(Vector_t * v, CompareFunction_t comparison_key);

void vector_print(Vector_t * v);


#endif