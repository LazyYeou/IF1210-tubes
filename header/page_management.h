#ifndef PAGE_MANAGEMENT_H
#define PAGE_MANAGEMENT_H

#include "set.h"
#include "map.h"
#include "matrix.h"
#include "linked_list.h"

void add_page(Set *db, Matrix *graph, const char *url);
void edit_page(Set *db, Map *cache, Matrix *graph, const char *url);
void delete_page(Set *db, Map *cache, Matrix *graph, TabList *tabs, const char *url);

#endif
