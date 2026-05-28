#ifndef SEARCH_H
#define SEARCH_H

#include "set.h"
#include "config.h"

/**
 * @brief Performs a standard search on a set of pages based on a query.
 * @param s Pointer to the Set of pages to search.
 * @param query The search query string.
 */
void search_pages(const Set *s, const char *query);

#endif