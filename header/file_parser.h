#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include "set.h"
#include "matrix.h"
#include "tab_list.h"

/**
 * @brief Membaca file web_pages.csv dan memasukkannya ke dalam ADT Set (Database).
 * 
 * @param filename Path menuju file web_pages.csv
 * @param db Pointer ke ADT Set yang sudah diinisialisasi
 * @return 1 jika sukses, 0 jika file gagal dibuka
 */
int parseWebPages(const char *filename, Set *db);

/**
 * @brief Membaca file linked_pages.csv dan membangun graf tautan di dalam ADT Matrix.
 * 
 * @param filename Path menuju file linked_pages.csv
 * @param graph Pointer ke ADT Matrix yang sudah diinisialisasi
 * @return 1 jika sukses, 0 jika file gagal dibuka
 */
int parseLinkedPages(const char *filename, Matrix *graph);

// Forward declaration untuk menghindari circular dependency
struct BrowserState;

/**
 * @brief Membaca file config.txt dan mengonfigurasi limit program serta merestorasi riwayat tab.
 * 
 * @param filename Path menuju file config.txt
 * @param state Pointer ke struct BrowserState utama
 * @return 1 jika sukses, 0 jika file gagal dibuka
 */
int parseConfig(const char *filename, struct BrowserState *state);

#endif
