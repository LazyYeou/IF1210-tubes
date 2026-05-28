#ifndef SET_H
#define SET_H

#include "types.h"
#include "config.h"

/**
 * @brief A Set data structure storing WebPage instances.
 */
typedef struct {
    WebPage *data;
    int size;
    int capacity;
} Set;

/**
 * @brief Initializes a Set with dynamic allocation.
 * @param s Pointer to the Set.
 * @param capacity Maximum capacity of the Set.
 */
void setInit(Set *s, int capacity);

/**
 * @brief Frees the memory used by a Set.
 * @param s Pointer to the Set.
 */
void setDeinit(Set *s);

/**
 * @brief Adds a WebPage to the Set.
 * @param s Pointer to the Set.
 * @param page The WebPage to add.
 * @return SUCCESS on success, FAILURE if full or URL already exists.
 */
int setAdd(Set *s, WebPage page);

/**
 * @brief Finds a WebPage in the Set based on URL.
 * @param s Pointer to the Set.
 * @param url The URL string to search.
 * @return Pointer to the WebPage if found, NULL otherwise.
 */
WebPage* setFind(Set *s, const char *url);

/**
 * @brief Finds a WebPage in the Set based on ID.
 * @param s Pointer to the Set.
 * @param id The integer ID to search.
 * @return Pointer to the WebPage if found, NULL otherwise.
 */
WebPage* setFindById(Set *s, int id);

/**
 * @brief Removes a WebPage from the Set based on URL.
 * @param s Pointer to the Set.
 * @param url The URL string of the page to remove.
 * @return SUCCESS on success, FAILURE if not found.
 */
int setRemove(Set *s, const char *url);
 
/**
 * @brief Checks whether a given URL exists in the Set.
 * @param s Pointer to the Set.
 * @param url The URL string to check.
 * @return SUCCESS if found, FAILURE otherwise.
 */
int setContains(Set *s, const char *url);
 
/**
 * @brief Retrieves a WebPage at a specific index in the Set.
 * @param s Pointer to the Set.
 * @param index The index.
 * @return Pointer to the WebPage, or NULL if out of bounds.
 */
WebPage *setGet(Set *s, int index);

/**
 * @brief Returns the current number of WebPages in the Set.
 * @param s Pointer to the Set.
 * @return Number of elements.
 */
int setSize(Set *s);

/**
 * @brief Checks if the Set is full.
 * @param s Pointer to the Set.
 * @return SUCCESS if full, FAILURE otherwise.
 */
int setIsFull(Set *s);
 
/**
 * @brief Checks if the Set is empty.
 * @param s Pointer to the Set.
 * @return SUCCESS if empty, FAILURE otherwise.
 */
int setIsEmpty(Set *s);

/**
 * @brief Generates a random value based on LCG algorithms.
 * @return LCG random integer.
 */
int LCG();

/**
 * @brief Gets an LCG random value within a specific range.
 * @param range Maximum boundary.
 * @return Random value in range.
 */
int getLCGRange(int range);

/**
 * @brief Replaces Set values according to LCG patterns.
 * @param S Pointer to the Set.
 */
void webPageLCG(Set *S);
 
#endif