#ifndef WEB_GRAPH_H
#define WEB_GRAPH_H

#include "map.h"
#include "set.h"
#include "tab.h"
#include "matrix.h"
#include "browser_nav.h" 

void openLinked(int indeksLinked, Tab *currentTab, Map *cache, Set *db, Matrix *graph);

#endif