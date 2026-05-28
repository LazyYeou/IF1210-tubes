#ifndef WEB_GRAPH_H
#define WEB_GRAPH_H

#include "map.h"
#include "set.h"
#include "tab.h"
#include "matrix.h"
#include "browser_nav.h" 

/**
 * @brief Opens a linked page by its index in the link graph.
 * @param indeksLinked The index of the linked page.
 * @param currentTab Pointer to the currently active Tab.
 * @param cache Pointer to the cache Map.
 * @param db Pointer to the database Set of pages.
 * @param graph Pointer to the link graph Matrix.
 */
void openLinked(int indeksLinked, Tab *currentTab, Map *cache, Set *db, Matrix *graph);

#endif