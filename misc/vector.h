#pragma once

#include <stdlib.h>

typedef struct {
    int *data;
    int size;
} Vector;

Vector make_vector(int size);

Vector make_vector_zero(int size);

void free_vector(Vector vec);

int vector_max(Vector vec);

int vector_max_idx(Vector vec);
