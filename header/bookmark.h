#ifndef BOOKMARK_H
#define BOOKMARK_H

#include "map.h"

/**
 * @brief Adds a bookmark to the bookmarks map.
 * @param bookmarks Pointer to the Map containing bookmarks.
 * @param alias The alias/name for the bookmark.
 * @param url The URL of the bookmark.
 */
void add_bookmark(Map *bookmarks, const char *alias, const char *url);

/**
 * @brief Displays all bookmarks in the map.
 * @param bookmarks Pointer to the Map containing bookmarks.
 */
void view_bookmark(Map *bookmarks);

/**
 * @brief Deletes a bookmark by its alias.
 * @param bookmarks Pointer to the Map containing bookmarks.
 * @param alias The alias of the bookmark to delete.
 */
void delete_bookmark(Map *bookmarks, const char *alias);

/**
 * @brief Opens a bookmark and returns its URL.
 * @param bookmarks Pointer to the Map containing bookmarks.
 * @param alias The alias of the bookmark to open.
 * @return The URL string associated with the alias, or NULL if not found.
 */
const char* open_bookmark(Map* bookmarks, const char *alias);

#endif