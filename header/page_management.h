#ifndef PAGE_MANAGEMENT_H
#define PAGE_MANAGEMENT_H

#include "set.h"
#include "map.h"
#include "matrix.h"
#include "tab_list.h"

/**
 * @brief Adds a new page to the database and link graph.
 * @param db Pointer to the database Set of pages.
 * @param graph Pointer to the link graph Matrix.
 * @param url The URL of the new page.
 */
void add_page(Set *db, Matrix *graph, const char *url);

/**
 * @brief Edits the content of an existing page.
 * @param db Pointer to the database Set of pages.
 * @param cache Pointer to the cache Map.
 * @param graph Pointer to the link graph Matrix.
 * @param url The URL of the page to edit.
 */
void edit_page(Set *db, Map *cache, Matrix *graph, const char *url);

/**
 * @brief Deletes a page from the system.
 * @param db Pointer to the database Set of pages.
 * @param cache Pointer to the cache Map.
 * @param graph Pointer to the link graph Matrix.
 * @param tabs Pointer to the active TabList.
 * @param url The URL of the page to delete.
 */
void delete_page(Set *db, Map *cache, Matrix *graph, TabList *tabs, const char *url);

#endif