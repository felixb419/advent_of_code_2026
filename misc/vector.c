#include "vector.h"

#include <limits.h>

Vector make_vector(int size) {
    return (Vector){.data = (int *)malloc(size * sizeof(int)), .size = size};
}

Vector make_vector_zero(int size) {
    return (Vector){.data = (int *)calloc(sizeof(int), size), .size = size};
}

void free_vector(Vector vector) { free(vector.data); }

int vector_max(Vector vec) {

    int max = INT_MIN;

    for (int i = 0; i < vec.size; i++) {
        if (vec.data[i] > max) {
            max = vec.data[i];
        }
    }

    return max;
}

int vector_max_idx(Vector vec) {

    int max_idx = 0;
    int max = INT_MIN;

    for (int i = 0; i < vec.size; i++) {
        if (vec.data[i] > max) {
            max_idx = i;
            max = vec.data[i];
        }
    }

    return max_idx;
}
