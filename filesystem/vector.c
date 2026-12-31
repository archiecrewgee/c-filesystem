#include "vector.h"

#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

static bool compare_ascending_byte(void * l, void * r) {
    return *(uint8_t *)l > *(uint8_t *)r;
}



Vector_t * vector_init(size_t element_size) {
    Vector_t * v = malloc(sizeof(*v));
    if (!v || element_size == 0u) return NULL;

    v->len = 0u;
    v->data_len = 2u;
    v->element_size = element_size;
    v->data = malloc(v->data_len * v->element_size);
    if (!v->data) {
        free(v);
        return NULL;
    }

    return v;
}


void vector_destroy(Vector_t * v) {
    if (!v) return;
    if (v->data) free(v->data);
    free(v);
}


void * vector_at(Vector_t * v, size_t i) {
    if (!v || i >= v->len) return NULL;
    return  v->data + (i * v->element_size);
}


void * vector_push_back(Vector_t * v, void * src) {
    if (!v || !src) return NULL;

    // reallocate array if len > data_len
    if (v->len + 1 > v->data_len) {
        void * new_data = realloc(v->data, v->data_len * 2u * v->element_size);
        if (!new_data) return NULL;
        v->data = new_data;
        v->data_len *= 2u;
    }

    void * new_element = v->data + (v->len * v->element_size);
    v->len++;
    memcpy(new_element, src, v->element_size);

    return new_element;
}


void * vector_pop(Vector_t * v, void * dst,  size_t i) {
    if (!v ||i >= v->len || v->len == 0u) return NULL; 

    void * popped_element = vector_at(v, i);

    // copy vector data (if dst is valid)
    memcpy(dst, popped_element, v->element_size);
    
    // remove by overwriting with copied data down
    void * remaining_elements = vector_at(v, i + 1u);
    if (remaining_elements) {
        memcpy(popped_element, remaining_elements, (v->len - i) * v->element_size);
    }
    
    // decrement vector len
    v->len--;

    return dst; 
}

void * vector_pop_front(Vector_t * v, void * dst) {
    return vector_pop(v, dst, 0);
}

void * vector_pop_back(Vector_t * v, void * dst) {
    return vector_pop(v, dst, v->len - 1);
}

void vector_print(Vector_t * v) {
    if (!v) {
        printf("vector is null\n");
        return;
    }
    printf("vector len: %lu / %lu [%lu]: ", v->len, v->data_len, v->element_size);
    for (size_t i = 0; i < v->len; i++) {
        printf("0x");
        for (size_t b = 0; b < v->element_size; b++) {
            printf("%x ", ((uint8_t *) vector_at(v, i))[b]);
        }
        if (i < v->len - 1u) printf(", ");
    }
    printf("\n");
}

void vector_clear(Vector_t * v) {
    memset(v->data, 0, v->element_size * v->data_len); 
    v->len = 0u;
}

void vector_bubble_sort(Vector_t * v, CompareFunction_t comparison_key) {
    if (!comparison_key) {
        comparison_key = compare_ascending_byte;
    }

    void * tmp = malloc(v->element_size);
    bool ordered = false;
    for (size_t i = 0; i < v->len && ordered == false; i++) {
        ordered = true;
        for (size_t left = i, right = i + 1; right < v->len - 1u; left++, right++) {
            void * left_ptr = vector_at(v, left);
            void * right_ptr = vector_at(v, right);
            if (comparison_key(left_ptr, right_ptr)) {
                ordered = false;
                memcpy(tmp, left_ptr, v->element_size);
                memcpy(left_ptr, right_ptr, v->element_size);
                memcpy(right_ptr, tmp, v->element_size);
            }
        }
    }

    free(tmp);
}
