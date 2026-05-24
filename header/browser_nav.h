#ifndef BROWSER_NAV_H
#define BROWSER_NAV_H

#include <stdbool.h>
#include "map.h"
#include "set.h"
#include "tab.h"
#include "matrix.h"

void openPage(Tab *currentTab, const char *urlTarget, Map *cache, Set *db, Matrix *graph, bool addToHistory);

#endif