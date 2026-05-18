#include "map.h"
#include <string.h>
#include <stdio.h>

static int mapFindIndex(Map *m, const char *key) {
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        if (m->entries[i].used && strcmp(m->entries[i].key, key) == 0) {
            return i;
        }
    }
    return -1;
}

static int mapFindEmpty(Map *m) {
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        if (!m->entries[i].used) {
            return i;
        }
    }
    return -1;
}

void mapInit(Map *m) {
    m->size           = 0;
    m->insert_counter = 0;
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        m->entries[i].used  = 0;
        m->entries[i].order = 0;
        m->entries[i].key[0]   = '\0';
        m->entries[i].value[0] = '\0';
    }
}

int mapPut(Map *m, const char *key, const char *value) {
    int idx = mapFindIndex(m, key);
    if (idx != -1) {
        strncpy(m->entries[idx].value, value, MAX_CONTENT_LEN - 1);
        m->entries[idx].value[MAX_CONTENT_LEN - 1] = '\0';
        m->entries[idx].order = ++m->insert_counter;
        return 1;
    }
    if (mapIsFull(m)) {
        mapEvict(m);
    }
    idx = mapFindEmpty(m);
    if (idx == -1) {
        return 0;
    }
    strncpy(m->entries[idx].key, key, MAX_URL_LEN - 1);
    strncpy(m->entries[idx].value, value, MAX_CONTENT_LEN - 1);
    m->entries[idx].key[MAX_URL_LEN - 1] = '\0';
    m->entries[idx].value[MAX_CONTENT_LEN - 1] = '\0';
    m->entries[idx].used  = 1;
    m->entries[idx].order = ++m->insert_counter;
    m->size++;
    return 1;
}

void mapEvict(Map *m) {
    int min_order = -1;
    int min_index = -1;
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        if (m->entries[i].used) {
            if (min_order == -1 || m->entries[i].order < min_order) {
                min_order = m->entries[i].order;
                min_index = i;
            }
        }
    }
    if (min_index != -1) {
        m->entries[min_index].used  = 0;
        m->entries[min_index].key[0]   = '\0';
        m->entries[min_index].value[0] = '\0';
        m->size--;
    }
}


char *mapGet(Map *m, const char *key) {
    int idx = mapFindIndex(m, key);
    if (idx == -1) {
        return NULL;
    }
    return m->entries[idx].value;
}

int mapRemove(Map *m, const char *key) {
    int idx = mapFindIndex(m, key);
    if (idx == -1) {
        return 0;
    }
    m->entries[idx].used     = 0;
    m->entries[idx].key[0]   = '\0';
    m->entries[idx].value[0] = '\0';
    m->size--;
    return 1;
}

int mapContains(Map *m, const char *key) {
    return mapFindIndex(m, key) != -1;
}

int mapSize(Map *m) {
    return m->size;
}

int mapIsFull(Map *m) {
    return m->size >= CACHE_MAX_AMOUNT;
}

int mapIsEmpty(Map *m) {
    return m->size == 0;
}
