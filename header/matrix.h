#ifndef MATRIX_H
#define MATRIX_H

#include "config.h"

/**
 * @brief Matrix structure to represent a link graph.
 */
typedef struct {
    int **data;
    int node_count;     
    int capacity;
} Matrix;

/**
 * @brief Initializes a matrix with dynamic allocation.
 * @param m Pointer to the matrix.
 * @param capacity Initial capacity for the matrix.
 */
void matrixInit(Matrix *m, int capacity);

/**
 * @brief Frees the memory used by a matrix.
 * @param m Pointer to the matrix.
 */
void matrixDeinit(Matrix *m);

/**
 * @brief Adds an edge from id_src to id_dst in the matrix.
 * @param m Pointer to the matrix.
 * @param id_src Source node id.
 * @param id_dst Destination node id.
 * @return SUCCESS on success, FAILURE if ids are invalid.
 */
int matrixAddEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Removes an edge from id_src to id_dst in the matrix.
 * @param m Pointer to the matrix.
 * @param id_src Source node id.
 * @param id_dst Destination node id.
 * @return SUCCESS on success, FAILURE if ids are invalid.
 */
int matrixRemoveEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Removes a node and all its related edges.
 * @param m Pointer to the matrix.
 * @param id id of the node to remove.
 * @return SUCCESS on success, FAILURE if id is invalid.
 */
int matrixRemoveNode(Matrix *m, int id);

/**
 * @brief Checks if an edge exists from id_src to id_dst.
 * @param m Pointer to the matrix.
 * @param id_src Source node id.
 * @param id_dst Destination node id.
 * @return SUCCESS if edge exists, FAILURE otherwise.
 */
int matrixHasEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Retrieves all nodes linked from a given source node.
 * @param m Pointer to the matrix.
 * @param id_src Source node id.
 * @param result Array to store the resulting linked node ids.
 * @return Number of linked nodes found, FAILURE if invalid id.
 */
int matrixGetLinked(Matrix *m, int id_src, int *result);

/**
 * @brief Checks if a given id is valid in the matrix limits.
 * @param m Pointer to the matrix.
 * @param id Node id to check.
 * @return SUCCESS if valid, FAILURE otherwise.
 */
int matrixIsValidId(Matrix *m, int id);

/**
 * @brief Gets the number of nodes currently in the matrix.
 * @param m Pointer to the matrix.
 * @return Number of nodes.
 */
int matrixGetNodeCount(Matrix *m);

/**
 * @brief Updates the node_count based on the maximum id used.
 * @param m Pointer to the matrix.
 * @param max_id The new max id to update to.
 */
void matrixUpdateNodeCount(Matrix *m, int max_id);

#endif