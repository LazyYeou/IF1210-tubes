#ifndef BOOKMARK_H
#define BOOKMARK_H

#include "map.h"

void add_bookmark(Map *bookmarks, const char *alias, const char *url);
void view_bookmark(Map *bookmarks);
void delete_bookmark(Map *bookmarks, const char *alias);
const char* open_bookmark(Map* bookmarks, const char *alias);

#endif