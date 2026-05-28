#ifndef MAP_H
#define MAP_H

#include "types.h"
#include "config.h"

/**
 * @brief A key-value pair entry for a Map.
 */
typedef struct {
    char key[MAX_URL_LEN];
    char value[MAX_CONTENT_LEN];
    int used;
    int order;
} MapEntry;

/**
 * @brief A map structure storing MapEntry items.
 */
typedef struct {
    MapEntry *entries;
    int size;
    int capacity;
    int insert_counter;
} Map;

/**
 * @brief Initializes a map with dynamic allocation.
 * @param m Pointer to the map.
 * @param capacity Maximum capacity for the map.
 */
void mapInit(Map *m, int capacity);

/**
 * @brief Frees the memory used by a map.
 * @param m Pointer to the map.
 */
void mapDeinit(Map *m);
 
/**
 * @brief Adds a key-value pair to the map, replacing older ones if full.
 * @param m Pointer to the map.
 * @param key The key string.
 * @param value The value string.
 * @return SUCCESS on success, FAILURE on failure.
 */
int mapPut(Map *m, const char *key, const char *value);
 
/**
 * @brief Retrieves a value associated with a specific key.
 * @param m Pointer to the map.
 * @param key The key string.
 * @return Pointer to the value if found, NULL otherwise.
 */
char *mapGet(Map *m, const char *key);
 
/**
 * @brief Removes a key-value pair from the map based on the key.
 * @param m Pointer to the map.
 * @param key The key string.
 * @return SUCCESS on success, FAILURE if key not found.
 */
int mapRemove(Map *m, const char *key);
 
/**
 * @brief Checks if a specific key exists in the map.
 * @param m Pointer to the map.
 * @param key The key string.
 * @return SUCCESS if key exists, FAILURE otherwise.
 */
int mapContains(Map *m, const char *key);
 
/**
 * @brief Removes the oldest entry from the map when it is full.
 * @param m Pointer to the map.
 */
void mapEvict(Map *m);
 
/**
 * @brief Gets the number of key-value pairs currently stored in the map.
 * @param m Pointer to the map.
 * @return Number of entries in the map.
 */
int mapSize(Map *m);
 
/**
 * @brief Checks if the map is full.
 * @param m Pointer to the map.
 * @return SUCCESS if full, FAILURE otherwise.
 */
int mapIsFull(Map *m);
 
/**
 * @brief Checks if the map is empty.
 * @param m Pointer to the map.
 * @return SUCCESS if empty, FAILURE otherwise.
 */
int mapIsEmpty(Map *m);

#endif