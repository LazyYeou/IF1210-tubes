#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/**
 * @brief Membentuk struct Page untuk menyimpan informasi halaman web
 */
typedef struct {
    int  id;
    char url[MAX_URL_LEN];
    char content[MAX_CONTENT_LEN];
} Page;

/*
 * Struct: DownloadItem
 * Satu entri dalam antrian unduhan
 */
typedef struct {
    char url[MAX_URL_LEN];
    int  ticks_remaining;  /* N = floor(len(url) / 5) + 2 */
} DownloadItem;

/*
 * Struct: CacheEntry
 * Satu slot dalam cache Map
 * access_order dipakai untuk strategi eviction (LRU / FIFO)
 */
typedef struct {
    char url[MAX_URL_LEN];
    char content[MAX_CONTENT_LEN];
    int  valid;         /* 1 = slot terisi, 0 = kosong */
    int  access_order; /* makin besar = makin baru diakses */
} CacheEntry;

#endif