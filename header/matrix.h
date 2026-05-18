#ifndef MATRIX_H
#define MATRIX_H

#include "config.h"

typedef struct {
    int data[MAX_WEB_PAGES][MAX_WEB_PAGES];
    int node_count;     
} Matrix;

void matrixInit(Matrix *m);

int matrixAddEdge(Matrix *m, int id_src, int id_dst);

int matrixRemoveEdge(Matrix *m, int id_src, int id_dst);

int matrixRemoveNode(Matrix *m, int id);

int matrixHasEdge(Matrix *m, int id_src, int id_dst);

int matrixGetLinked(Matrix *m, int id_src, int *result);

int matrixIsValidId(int id);

int matrixGetNodeCount(Matrix *m);

void matrixUpdateNodeCount(Matrix *m, int max_id);

#endif
