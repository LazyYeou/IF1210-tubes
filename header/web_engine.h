#ifndef WEB_ENGINE_H
#define WEB_ENGINE_H

#include "types.h"
#include "set.h"
#include "matrix.h"
#include "map.h"
#include "tab_list.h"
#include "queue.h"

// wrapper untuk menyimpan semua state browser
typedef struct BrowserState {
    Set db;
    Matrix graph;
    Map cache;
    Map bookmarks;
    TabList tabs;
    Queue downloadQueue;
    int tabCounter;
} BrowserState;

// controller functions
void initBrowserState(BrowserState *state);
void deinitBrowserState(BrowserState *state);
void loadData(BrowserState *state);
void printBanner();
void runSimulator(BrowserState *state);
void processCommand(BrowserState *state, char *cmd, char *arg);

#endif
