#include "../header/matrix.h"
#include <string.h>

void matrixInit(Matrix *m) {
    m->node_count = 0;
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        for (int j = 0; j < MAX_WEB_PAGES; j++) {
            m->data[i][j] = 0;
        }
    }
}

int matrixIsValidId(int id) {
    return id >= 0 && id < MAX_WEB_PAGES;
}

int matrixAddEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(id_src) || !matrixIsValidId(id_dst)) {
        return 0;
    }
    m->data[id_src][id_dst] = 1;
    return 1;
}


int matrixRemoveEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(id_src) || !matrixIsValidId(id_dst)) {
        return 0;
    }
    m->data[id_src][id_dst] = 0;
    return 1;
}

int matrixRemoveNode(Matrix *m, int id) {
    if (!matrixIsValidId(id)) {
        return 0;
    }
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        m->data[id][i] = 0;
        m->data[i][id] = 0;
    }
    return 1;
}

int matrixHasEdge(Matrix *m, int id_src, int id_dst) {
    if (!matrixIsValidId(id_src) || !matrixIsValidId(id_dst)) {
        return 0;
    }
    return m->data[id_src][id_dst] == 1;
}

int matrixGetLinked(Matrix *m, int id_src, int *result) {
    int count = 0;
    if (!matrixIsValidId(id_src)) {
        return 0;
    }
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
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