#include "../misc/vector.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int LINE_SIZE = 32;

int count_lines(const char *path) {

    FILE *file = fopen(path, "r");

    char line[LINE_SIZE];
    int count = 0;

    while (fgets(line, LINE_SIZE, file) != NULL) {
        count++;
    }

    fclose(file);

    return count;
}

Vector parse_ids(const char *path, int id_count) {

    FILE *file = fopen(path, "r");

    Vector res = make_vector(id_count);

    char line[LINE_SIZE];

    for (int i = 0; i < id_count; i++) {
        fgets(line, LINE_SIZE, file);
        res.data[i] = atoi(line);
    }

    fclose(file);

    return res;
}

Vector get_occs(Vector ids, int max) {

    Vector occs = make_vector_zero(max);

    for (int i = 0; i < ids.size; i++) {
        occs.data[ids.data[i]]++;
    }

    return occs;
}

int vector_min_nonzero_idx(Vector vec) {

    int min_idx = 0;
    int min = INT_MAX;

    for (int i = 0; i < vec.size; i++) {

        if (vec.data[i] > 0 && vec.data[i] < min) {
            min_idx = i;
            min = vec.data[i];
        }
    }

    return min_idx;
}

void n_most_common(int n, Vector id_occs) {

    Vector occs_local = make_vector(id_occs.size);
    memcpy(occs_local.data, id_occs.data, id_occs.size * sizeof(int));

    const int RES_NUM = 3;
    int prod = 1;

    for (int i = 0; i < RES_NUM; i++) {

        int most_common = vector_max_idx(occs_local);

        prod *= most_common;
        printf("#%i most common: %i\n", i + 1, most_common);

        occs_local.data[most_common] = INT_MIN;
    }

    printf("prod: %i\n", prod);
}

void n_least_common(int n, Vector id_occs) {

    Vector occs_local = make_vector(id_occs.size);
    memcpy(occs_local.data, id_occs.data, id_occs.size * sizeof(int));

    const int RES_NUM = 3;
    int prod = 1;

    for (int i = 0; i < RES_NUM; i++) {

        int least_common = vector_min_nonzero_idx(occs_local);

        prod *= least_common;
        printf("#%i least common: %i\n", i + 1, least_common);

        occs_local.data[least_common] = INT_MAX;
    }

    printf("prod: %i\n", prod);
}

int main(int argc, char **argv) {

    if (argc != 2) {
        fprintf(stderr, "path to ids must be given as a parameter\n");
    }

    const char *path = argv[1];

    int id_count = count_lines(path);

    Vector ids = parse_ids(path, id_count);

    int max_id = vector_max(ids);

    Vector id_occs = get_occs(ids, max_id);

    n_most_common(3, id_occs);

    putchar('\n');

    n_least_common(3, id_occs);

    free_vector(ids);
    free_vector(id_occs);

    return 0;
}
