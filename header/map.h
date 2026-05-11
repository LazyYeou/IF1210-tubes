#ifndef MAP_H
#define MAP_H

#include "types.h"

/*
 * Struct: Map
 * Cache URL → konten, kapasitas CACHE_MAX_AMOUNT
 * Strategi eviction dibebaskan (implementasi pilih LRU / FIFO)
 */
typedef struct {
    CacheEntry entries[CACHE_MAX_AMOUNT];
    int        count;          /* jumlah slot terisi saat ini */
    int        access_clock;  /* counter global untuk LRU */
} Map;

/* --- Operasi Map --- */

/*
 * createMap
 * Output : Map kosong, semua entry.valid = 0
 */
Map createMap();

/*
 * cacheInsert
 * Input  : map*, url (key), content (value)
 * Output : SUCCESS selalu
 * Efek   : jika penuh, evict dulu lalu insert
 *          jika URL sudah ada, update konten + access_order
 */
int cacheInsert(Map *map, const char *url, const char *content);

/*
 * cacheGet
 * Input  : map*, url
 * Output : pointer ke content string jika cache-hit, NULL jika miss
 * Efek   : memperbarui access_order entry yang ditemukan
 */
char *cacheGet(Map *map, const char *url);

/*
 * cacheDelete
 * Input  : map*, url
 * Output : SUCCESS / NOT_FOUND
 * Efek   : menandai entry sebagai tidak valid (valid = 0)
 */
int cacheDelete(Map *map, const char *url);

/*
 * isCached
 * Input  : map*, url
 * Output : 1 jika ada di cache, 0 jika tidak
 */
int isCached(Map *map, const char *url);

/*
 * isMapFull
 * Output : 1 jika count == CACHE_MAX_AMOUNT
 */
int isMapFull(Map *map);

/*
 * evictOne
 * Input  : map*
 * Output : index slot yang dievict
 * Efek   : menghapus entry dengan access_order terkecil (LRU)
 *          atau entry pertama masuk (FIFO) — sesuai pilihan implementor
 */
int evictOne(Map *map);

/*
 * clearMap
 * Efek   : mengosongkan seluruh cache (semua valid = 0, count = 0)
 */
void clearMap(Map *map);

#endif