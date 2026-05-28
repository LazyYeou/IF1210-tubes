#ifndef BROWSER_NAV_H
#define BROWSER_NAV_H

#include <stdbool.h>
#include "map.h"
#include "set.h"
#include "tab.h"
#include "matrix.h"

/**
 * @brief Opens a specified target URL in the current tab.
 * @param currentTab Pointer to the currently active Tab.
 * @param urlTarget The URL to open.
 * @param cache Pointer to the cache Map.
 * @param db Pointer to the database Set of pages.
 * @param graph Pointer to the link graph Matrix.
 * @param addToHistory Flag indicating whether to add this page to the tab history.
 */
void openPage(Tab *currentTab, const char *urlTarget, Map *cache, Set *db, Matrix *graph, bool addToHistory);

#endif