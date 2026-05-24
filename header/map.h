#ifndef MAP_H
#define MAP_H

#include "types.h"
#include "config.h"

typedef struct {
    char key[MAX_URL_LEN];
    char value[MAX_CONTENT_LEN];
    int used;
    int order;
} MapEntry;

typedef struct {
    MapEntry *entries;
    int size;
    int capacity;
    int insert_counter;
} Map;

/**
 * @brief Inisialisasi map dengan alokasi dinamis.
 * 
 * @param m 
 * @param capacity
 */
void mapInit(Map *m, int capacity);

/**
 * @brief Membebaskan memori yang digunakan oleh map.
 * 
 * @param m 
 */
void mapDeinit(Map *m);
 
/**
 * @brief Menambahkan pasangan key-value ke dalam map. Jika key sudah ada, nilai akan diperbarui dan urutan disesuaikan. Jika map penuh, entry dengan urutan tertua akan dihapus terlebih dahulu.
 * 
 * @param m 
 * @param key 
 * @param value 
 * @return 1 jika berhasil, 0 jika tidak berhasil.
 */
int mapPut(Map *m, const char *key, const char *value);
 
/**
 * @brief Mendapatkan nilai yang terkait dengan key tertentu. 
 * 
 * @param m 
 * @param key 
 * @return pointer ke nilai jika key ditemukan, NULL jika key tidak ditemukan.
 */
char *mapGet(Map *m, const char *key);
 
/**
 * @brief Menghapus pasangan key-value dari map berdasarkan key.
 * 
 * @param m 
 * @param key 
 * @return 1 jika berhasil, 0 jika key tidak ditemukan.
 */
int mapRemove(Map *m, const char *key);
 
/**
 * @brief Mengecek apakah key tertentu ada dalam map.
 * 
 * @param m 
 * @param key 
 * @return 1 jika key ada, 0 jika tidak.
 */
int mapContains(Map *m, const char *key);
 
/**
 * @brief Menghapus entry dengan urutan tertua dari map ketika map penuh.
 * 
 * @param m 
 */
void mapEvict(Map *m);
 
/**
 * @brief Mendapatkan jumlah pasangan key-value yang saat ini disimpan dalam map.
 * 
 * @param m 
 * @return jumlah pasangan key-value dalam map.
 */
int mapSize(Map *m);
 
/**
 * @brief Mengecek apakah map sudah penuh
 * 
 * @param m 
 * @return 1 jika map penuh, 0 jika tidak.
 */
int mapIsFull(Map *m);
 
/**
 * @brief Mengecek apakah map kosong
 * 
 * @param m 
 * @return 1 jika map kosong, 0 jika tidak.
 */
int mapIsEmpty(Map *m);

#endif