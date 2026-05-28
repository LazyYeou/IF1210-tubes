#ifndef ADVANCED_SEARCH_H
#define ADVANCED_SEARCH_H

#include "set.h"

/**
 * @brief Do an advanced search on a set of pages based on a query.
 * @param s Pointer to the Set of pages to search.
 * @param query The search query string.
 */
void advanced_search_pages(const Set *s, const char *query);

#endif