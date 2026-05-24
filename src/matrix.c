#include "../header/matrix.h"
#include <stdlib.h>

void matrixInit(Matrix *m, int capacity) {
    int i, j;
    m->capacity = capacity;
    m->node_count = 0;

    if (capacity > 0) {
        m->data = (int **)malloc(capacity * sizeof(int *));
        for (i = 0; i < capacity; i++) {
            m->data[i] = (int *)malloc(capacity * sizeof(int));
            for (j = 0; j < capacity; j++) {
                m->data[i][j] = 0;
            }
        }
    } else {
        m->data = NULL;
    }
}

void matrixDeinit(Matrix *m) {
    if (m->data != NULL) {
        for (int i = 0; i < m->capacity; i++) {
            free(m->data[i]);
        }
        free(m->data);
        m->data = NULL;
    }
    m->capacity = 0;
    m->node_count = 0;
}

int matrixIsValidId(Matrix *m, int id) {
    return (id >= 0 && id < m->capacity);
}

int matrixAddEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(m, id_src) || !matrixIsValidId(m, id_dst)) {
        return 0;
    }
    m->data[id_src][id_dst] = 1;
    return 1;
}
int matrixRemoveEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(m, id_src) || !matrixIsValidId(m, id_dst)) {
        return 0;
    }
    m->data[id_src][id_dst] = 0;
    return 1;
}

int matrixRemoveNode(Matrix *m, int id) {
    int i;
    if (!matrixIsValidId(m, id)) {
        return 0;
    }
    for (i = 0; i < m->capacity; i++) {
        m->data[id][i] = 0;
        m->data[i][id] = 0;
    }
    return 1;
}

int matrixHasEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(m, id_src) || !matrixIsValidId(m, id_dst)) {
        return 0;
    }
    return m->data[id_src][id_dst];
}

int matrixGetLinked(Matrix *m, int id_src, int *result) {
    int i;
    int count = 0;
    if (!matrixIsValidId(m, id_src)) {
        return 0;
    }
    for (i = 0; i < m->capacity; i++) {
        if (m->data[id_src][i] == 1) {
            result[count] = i;
            count++;
        }
    }
    return count;
}

int matrixGetNodeCount(Matrix *m) {
    return m->node_count;
}

void matrixUpdateNodeCount(Matrix *m, int max_id) {
    if (max_id + 1 > m->node_count) {
        m->node_count = max_id + 1;
    }
}