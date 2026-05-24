#ifndef MATRIX_H
#define MATRIX_H

#include "config.h"

typedef struct {
    int **data;
    int node_count;     
    int capacity;
} Matrix;

/**
 * @brief Inisialisasi matriks dengan alokasi dinamis.
 * 
 * @param m 
 * @param capacity
 */
void matrixInit(Matrix *m, int capacity);

/**
 * @brief Membebaskan memori yang digunakan oleh matriks.
 * 
 * @param m 
 */
void matrixDeinit(Matrix *m);

/**
 * @brief Menambahkan edge dari id_src ke id_dst.
 * 
 * @param m 
 * @param id_src 
 * @param id_dst 
 * @return 1 jika berhasil, 0 jika id_src atau id_dst tidak valid.
 */
int matrixAddEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Menghapus edge dari id_src ke id_dst.
 * 
 * @param m 
 * @param id_src 
 * @param id_dst 
 * @return 1 jika berhasil, 0 jika id_src atau id_dst tidak valid.
 */
int matrixRemoveEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Menghapus node dengan id tertentu dan semua edge yang terkait.
 * 
 * @param m 
 * @param id 
 * @return 1 jika berhasil, 0 jika id tidak valid.
 */
int matrixRemoveNode(Matrix *m, int id);

/**
 * @brief Mengecek apakah ada edge dari id_src ke id_dst.
 * 
 * @param m 
 * @param id_src 
 * @param id_dst 
 * @return 1 jika ada edge, 0 jika tidak ada atau id_src/id_dst tidak valid.
 */
int matrixHasEdge(Matrix *m, int id_src, int id_dst);

/**
 * @brief Mendapatkan semua node yang terhubung dari id_src dan menyimpannya dalam array result.
 * 
 * @param m 
 * @param id_src 
 * @param result 
 * @return jumlah node yang terhubung, atau 0 jika id_src tidak valid.
 */
int matrixGetLinked(Matrix *m, int id_src, int *result);

/**
 * @brief Mengecek apakah id valid.
 * 
 * @param id 
 * @return 1 jika id valid, 0 jika tidak valid.
 */
int matrixIsValidId(Matrix *m, int id);

/**
 * @brief Mendapatkan jumlah node yang saat ini ada dalam matriks.
 * 
 * @param m 
 * @return jumlah node dalam matriks.
 */
int matrixGetNodeCount(Matrix *m);

/**
 * @brief Memperbarui node_count berdasarkan id maksimum yang digunakan dalam matriks.
 * 
 * @param m 
 * @param max_id 
 */
void matrixUpdateNodeCount(Matrix *m, int max_id);

#endif
