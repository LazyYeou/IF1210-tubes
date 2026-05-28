#ifndef WEB_ENGINE_H
#define WEB_ENGINE_H

#include "types.h"
#include "set.h"
#include "matrix.h"
#include "map.h"
#include "tab_list.h"
#include "queue.h"

/**
 * @brief Global wrapper storing the entire browser state.
 */
typedef struct BrowserState {
    Set db;
    Matrix graph;
    Map cache;
    Map bookmarks;
    TabList tabs;
    Queue downloadQueue;
    int tabCounter;
} BrowserState;

/**
 * @brief Initializes the browser state structures.
 * @param state Pointer to the BrowserState.
 */
void initBrowserState(BrowserState *state);

/**
 * @brief Deinitializes and frees the browser state structures.
 * @param state Pointer to the BrowserState.
 */
void deinitBrowserState(BrowserState *state);

/**
 * @brief Loads the initial data for the browser.
 * @param state Pointer to the BrowserState.
 */
void loadData(BrowserState *state);

/**
 * @brief Prints the application banner to standard output.
 */
void printBanner();

/**
 * @brief Runs the main application loop.
 * @param state Pointer to the BrowserState.
 */
void runSimulator(BrowserState *state);

/**
 * @brief Processes a single user command.
 * @param state Pointer to the BrowserState.
 * @param cmd The command string.
 * @param arg The argument string for the command.
 */
void processCommand(BrowserState *state, char *cmd, char *arg);

#endif