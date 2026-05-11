#include "../header/map.h"
#include <string.h>

Map createMap() {
    Map m;

    m.count = 0;
    m.access_clock = 0;

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        m.entries[i].valid = 0;
    }

    return m;
}

int cacheInsert(Map *map, const char *url, const char *content) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            strcpy(map->entries[i].content, content);

            map->access_clock++;
            map->entries[i].access_order = map->access_clock;

            return SUCCESS;
        }
    }

    int idx = -1;

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (!map->entries[i].valid) {
            idx = i;
            break;
        }
    }

    if (idx == -1) {
        idx = evictOne(map);
    } else {
        map->count++;
    }

    strcpy(map->entries[idx].url, url);
    strcpy(map->entries[idx].content, content);

    map->entries[idx].valid = 1;

    map->access_clock++;
    map->entries[idx].access_order = map->access_clock;

    return SUCCESS;
}

char *cacheGet(Map *map, const char *url) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            strcmp(map->entries[i].url, url) == 0) {

            map->access_clock++;
            map->entries[i].access_order = map->access_clock;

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

    return (cacheGet(map, url) != NULL);
}

int isMapFull(Map *map) {

    return (map->count == CACHE_MAX_AMOUNT);
}

int evictOne(Map *map) {

    int idx = -1;
    int minAccess = 999999999;

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {

        if (map->entries[i].valid &&
            map->entries[i].access_order < minAccess) {

            minAccess = map->entries[i].access_order;
            idx = i;
        }
    }

    map->entries[idx].valid = 0;

    return idx;
}

void clearMap(Map *map) {

    for (int i = 0; i < CACHE_MAX_AMOUNT; i++) {
        map->entries[i].valid = 0;
    }

    map->count = 0;
    map->access_clock = 0;
}
