#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/**
 * @brief Struktur data untuk menyimpan informasi tentang halaman web.
 * 
 */
typedef struct {
    int id;
    char url[MAX_URL_LEN];
    char content[MAX_CONTENT_LEN];
} WebPage;

/**
 * @brief Struktur data untuk menyimpan informasi tentang halaman yang tertaut.
 * 
 */
typedef struct {
    int id;
    int source_id;
    int target_id;
} LinkedPage;

typedef struct {
    char url[MAX_URL_LEN];
    int total_ticks;
    int remaining_ticks;
} DownloadItem;

#endif