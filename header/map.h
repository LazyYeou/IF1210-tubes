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
    MapEntry entries[MAX_WEB_PAGES];
    int size;
    int insert_counter;
} Map;

void mapInit(Map *m);
 
int mapPut(Map *m, const char *key, const char *value);
 
char *mapGet(Map *m, const char *key);
 
int mapRemove(Map *m, const char *key);
 
int mapContains(Map *m, const char *key);
 
void mapEvict(Map *m);
 
int mapSize(Map *m);
 
int mapIsFull(Map *m);
 
int mapIsEmpty(Map *m);

#endif