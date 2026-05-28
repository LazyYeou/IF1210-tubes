#include "map.h"
#include <string.h>
#include <limits.h>

Map createMap() {
    Map m;

    m.count = 0;
    m.access_clock = 0;

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        m.entries[i].valid = 0;
        m.entries[i].access_order = 0;

        m.entries[i].url[0] = '\0';
        m.entries[i].content[0] = '\0';
    }

    return m;
}

int cacheInsert(Map *map, const char *url, const char *content) {

    /* cek apakah URL sudah ada */
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            strcpy(map->entries[i].content, content);

            map->access_clock++;
            map->entries[i].access_order =
                map->access_clock;

            return SUCCESS;
        }
    }

    int idx = -1;

    /* cari slot kosong */
    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (!map->entries[i].valid) {
            idx = i;
            break;
        }
    }

    /* kalau penuh -> eviction */
    if (idx == -1) {
        idx = evictOne(map);
    } else {
        map->count++;
    }

    strcpy(map->entries[idx].url, url);
    strcpy(map->entries[idx].content, content);

    map->entries[idx].valid = 1;

    map->access_clock++;
    map->entries[idx].access_order =
        map->access_clock;

    return SUCCESS;
}

char *cacheGet(Map *map, const char *url) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            map->access_clock++;

            map->entries[i].access_order =
                map->access_clock;

            return map->entries[i].content;
        }
    }

    return NULL;
}

int cacheDelete(Map *map, const char *url) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            map->entries[i].valid = 0;

            map->count--;

            return SUCCESS;
        }
    }

    return NOT_FOUND;
}

int isCached(Map *map, const char *url) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            return 1;
        }
    }

    return 0;
}

int isMapFull(Map *map) {

    return (map->count >= CACHE_MAX_AMOUNT);
}

int evictOne(Map *map) {

    int idx = -1;
    int minAccess = INT_MAX;

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            map->entries[i].access_order < minAccess) {

            minAccess =
                map->entries[i].access_order;

            idx = i;
        }
    }

    if (idx != -1) {

        map->entries[idx].valid = 0;
    }

    return idx;
}

void clearMap(Map *map) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        map->entries[i].valid = 0;

        map->entries[i].access_order = 0;

        map->entries[i].url[0] = '\0';

        map->entries[i].content[0] = '\0';
    }

    map->count = 0;

    map->access_clock = 0;
}
