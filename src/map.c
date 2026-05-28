#include "../header/map.h"
#include <string.h>
#include <stdlib.h>
#include "../header/config.h"

// Function untuk generate hash dari key menggunakan algoritma DJB2
static unsigned int hash(Map *m, const char *key) {
    unsigned int h = 5381;
    int c;

    while ((c = *key++)) {
        h = ((h << 5) + h) + c;
    }

    return h % m->capacity;
}

// Function untuk mencari index key pada hashmap
static int mapFindIndex(Map *m, const char *key) {
    unsigned int idx;
    unsigned int start_idx;

    idx = hash(m, key);
    start_idx = idx;
    // Linear probing
    while (m->entries[idx].used) {

        // Jika key ditemukan
        if (strcmp(m->entries[idx].key, key) == 0) {
            return idx;
        }
        // Geser ke index berikutnya
        idx = (idx + 1) % m->capacity;
        // Sudah muter satu tabel penuh
        if (idx == start_idx) {
            break;
        }
    }
    // Key tidak ditemukan
    return -1;
}

// Inisialisasi map
void mapInit(Map *m, int capacity) {
    int i;

    m->capacity = capacity;
    m->size = 0;
    m->insert_counter = 0;

    if (capacity > 0) {
        m->entries = (MapEntry*) malloc(capacity * sizeof(MapEntry));
        for (i = 0; i < capacity; i++) {
            m->entries[i].used = 0;
            m->entries[i].order = 0;
            m->entries[i].key[0] = '\0';
            m->entries[i].value[0] = '\0';
        }
    } else {
        m->entries = NULL;
    }
}

void mapDeinit(Map *m) {
    if (m->entries != NULL) {
        free(m->entries);
        m->entries = NULL;
    }
    m->capacity = 0;
    m->size = 0;
    m->insert_counter = 0;
}

// Menambahkan key-value ke map
int mapPut(Map *m, const char *key, const char *value) {

    int existing_idx;
    unsigned int idx;

    // Cek apakah key sudah ada
    existing_idx = mapFindIndex(m, key);

    // Update value jika key sudah ada
    if (existing_idx != -1) {

        strncpy(
            m->entries[existing_idx].value,
            value,
            MAX_CONTENT_LEN - 1
        );

        m->entries[existing_idx].value[MAX_CONTENT_LEN - 1] = '\0';

        // Update order terbaru
        m->entries[existing_idx].order = ++m->insert_counter;

        return SUCCESS;
    }

    // Jika penuh, hapus entry tertua
    if (mapIsFull(m)) {
        mapEvict(m);
    }

    // Cari posisi berdasarkan hash
    idx = hash(m, key);

    // Linear probing jika collision
    while (m->entries[idx].used) {
        idx = (idx + 1) % m->capacity;
    }

    // Copy key
    strncpy(
        m->entries[idx].key,
        key,
        MAX_URL_LEN - 1
    );

    m->entries[idx].key[MAX_URL_LEN - 1] = '\0';

    // Copy value
    strncpy(
        m->entries[idx].value,
        value,
        MAX_CONTENT_LEN - 1
    );

    m->entries[idx].value[MAX_CONTENT_LEN - 1] = '\0';

    // Tandai slot terpakai
    m->entries[idx].used = 1;

    // Simpan urutan insert
    m->entries[idx].order = ++m->insert_counter;

    // Tambah size map
    m->size++;

    return SUCCESS;
}

// Mengambil value berdasarkan key
char *mapGet(Map *m, const char *key) {

    int idx;

    idx = mapFindIndex(m, key);

    // Jika ditemukan
    if (idx != -1) {
        return m->entries[idx].value;
    }

    // Jika tidak ditemukan
    return NULL;
}

// Menghapus key-value dari map
int mapRemove(Map *m, const char *key) {

    int idx;

    idx = mapFindIndex(m, key);

    // Key tidak ditemukan
    if (idx == -1) {
        return FAILURE;
    }

    // Kosongkan entry
    m->entries[idx].used = 0;
    m->entries[idx].order = 0;

    m->entries[idx].key[0] = '\0';
    m->entries[idx].value[0] = '\0';

    m->size--;

    return SUCCESS;
}

// Mengecek apakah key ada
int mapContains(Map *m, const char *key) {
    return (mapFindIndex(m, key) != -1);
}

// Menghapus entry tertua
void mapEvict(Map *m) {

    int i;
    int oldest_idx = -1;
    int oldest_order = 0;

    // Cari order paling kecil
    for (i = 0; i < m->capacity; i++) {

        if (m->entries[i].used) {

            if (oldest_idx == -1 ||
                m->entries[i].order < oldest_order) {

                oldest_idx = i;
                oldest_order = m->entries[i].order;
            }
        }
    }

    // Hapus entry tertua
    if (oldest_idx != -1) {

        m->entries[oldest_idx].used = 0;
        m->entries[oldest_idx].order = 0;

        m->entries[oldest_idx].key[0] = '\0';
        m->entries[oldest_idx].value[0] = '\0';

        m->size--;
    }
}

// Mengembalikan jumlah elemen pada map
int mapSize(Map *m) {
    return m->size;
}

// Mengecek apakah map penuh
int mapIsFull(Map *m) {
    return (m->size >= m->capacity);
}

// Mengecek apakah map kosong
int mapIsEmpty(Map *m) {
    return (m->size == 0);
}
