#ifndef F03_OPENPAGE_H
#define F03_OPENPAGE_H

#include "map.h"
#include "set.h"
#include "tab.h"
#include "matrix.h"

void openPage(Tab *currentTab, const char *urlTarget, Map *cache, Set *db, Matrix *graph);

#endif