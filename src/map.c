#include "map.h"
#include <string.h>

// Cari index key dalam map
static int mapFindIndex(Map *m, const char *key) {
    int i;

    for (i = 0; i < MAX_WEB_PAGES; i++) {
        if (m->entries[i].used && strcmp(m->entries[i].key, key) == 0) {
            return i;
        }
    }

    return -1;
}

// Inisialisasi map
void mapInit(Map *m) {
    int i;

    m->size = 0;
    m->insert_counter = 0;

    for (i = 0; i < MAX_WEB_PAGES; i++) {
        m->entries[i].used = 0;
        m->entries[i].order = 0;

        m->entries[i].key[0] = '\0';
        m->entries[i].value[0] = '\0';
    }
}

// Tambah atau update key-value
int mapPut(Map *m, const char *key, const char *value) {
    int idx;
    int i;

    // Update jika key sudah ada
    idx = mapFindIndex(m, key);

    if (idx != -1) {
        strncpy(m->entries[idx].value, value, MAX_CONTENT_LEN - 1);
        m->entries[idx].value[MAX_CONTENT_LEN - 1] = '\0';
        m->entries[idx].order = ++m->insert_counter;
        return 1;
    }

    // Hapus entry tertua jika penuh
    if (mapIsFull(m)) {
        mapEvict(m);
    }

    // Cari slot kosong
    for (i = 0; i < MAX_WEB_PAGES; i++) {
        if (!m->entries[i].used) {

            strncpy(m->entries[i].key, key, MAX_URL_LEN - 1);
            m->entries[i].key[MAX_URL_LEN - 1] = '\0';

            strncpy(m->entries[i].value, value, MAX_CONTENT_LEN - 1);
            m->entries[i].value[MAX_CONTENT_LEN - 1] = '\0';

            m->entries[i].used = 1;
            m->entries[i].order = ++m->insert_counter;

            m->size++;

            return 1;
        }
    }

    return 0;
}

// Ambil value berdasarkan key
char *mapGet(Map *m, const char *key) {
    int idx;

    idx = mapFindIndex(m, key);

    if (idx != -1) {
        return m->entries[idx].value;
    }

    return NULL;
}

// Hapus key-value dari map
int mapRemove(Map *m, const char *key) {
    int idx;

    idx = mapFindIndex(m, key);

    if (idx == -1) {
        return 0;
    }

    m->entries[idx].used = 0;
    m->entries[idx].order = 0;

    m->entries[idx].key[0] = '\0';
    m->entries[idx].value[0] = '\0';

    m->size--;

    return 1;
}

// Cek apakah key ada
int mapContains(Map *m, const char *key) {
    return (mapFindIndex(m, key) != -1);
}

// Hapus entry dengan order tertua
void mapEvict(Map *m) {
    int i;
    int oldest_idx = -1;
    int oldest_order = 0;

    for (i = 0; i < MAX_WEB_PAGES; i++) {

        if (m->entries[i].used) {

            if (oldest_idx == -1 ||
                m->entries[i].order < oldest_order) {

                oldest_idx = i;
                oldest_order = m->entries[i].order;
            }
        }
    }

    if (oldest_idx != -1) {

        m->entries[oldest_idx].used = 0;
        m->entries[oldest_idx].order = 0;

        m->entries[oldest_idx].key[0] = '\0';
        m->entries[oldest_idx].value[0] = '\0';

        m->size--;
    }
}

// Ambil jumlah elemen map
int mapSize(Map *m) {
    return m->size;
}

// Cek apakah map penuh
int mapIsFull(Map *m) {
    return (m->size >= MAX_WEB_PAGES);
}

// Cek apakah map kosong
int mapIsEmpty(Map *m) {
    return (m->size == 0);
}
