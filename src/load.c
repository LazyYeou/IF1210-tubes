#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/load.h"
#include "../header/file_parser.h"
#include "../header/config.h"

int loadFromFolder(const char *folder, BrowserState *state) {
    char command[MAX_CMD_LEN];
    char cleanPath[MAX_DIR_LEN];
    char path[MAX_PATH_LEN];

    // get clean path
    strncpy(cleanPath, folder, sizeof(cleanPath)-1);
    cleanPath[sizeof(cleanPath)-1] = '\0';
    size_t len = strlen(cleanPath);
    if (len > 0 && (cleanPath[len-1] == '/' || cleanPath[len-1] == '\\')) {
        cleanPath[len-1] = '\0';
    }

    // check if folder exists
    snprintf(command, sizeof(command), "test -d \"%s\"", cleanPath);
    if (system(command) != 0) {
        return FAILURE;
    }

    // cleanup current state before loading new data
    deinitBrowserState(state);
    

    char baseDir[MAX_DIR_LEN];
    strncpy(baseDir, folder, sizeof(baseDir)-1);
    baseDir[sizeof(baseDir)-1] = '\0';
    size_t blen = strlen(baseDir);
    if (blen > 0 && baseDir[blen-1] != '/' && baseDir[blen-1] != '\\') {
        strncat(baseDir, "/", sizeof(baseDir) - blen - 1);
    }

    
    // load config.txt 
    snprintf(path, sizeof(path), "%sconfig.txt", baseDir);
    if (parseConfig(path, state) == FAILURE) {
        // handler if config.txt not found or failed to parse
        setInit(&state->db, MAX_WEB_PAGES);
        matrixInit(&state->graph, MAX_WEB_PAGES);
        mapInit(&state->cache, CACHE_MAX_AMOUNT);
        tabListInit(&state->tabs, TABS_MAX_AMOUNT);
        state->downloadQueue = createQueue(DOWNLOAD_MAX_AMOUNT);

        TabNode *initialNode = (TabNode*) malloc(sizeof(TabNode));
        initialNode->tab = tabCreate("TAB_1", MAX_HISTORY_PER_TAB);
        tabListAppend(&state->tabs, initialNode);
        state->tabCounter = 1;
    } else {
        state->tabCounter = state->tabs.size;
    }

    // load web_pages.csv
    snprintf(path, sizeof(path), "%sweb_pages.csv", baseDir);
    parseWebPages(path, &state->db);

    // load linked_pages.csv
    snprintf(path, sizeof(path), "%slinked_pages.csv", baseDir);
    parseLinkedPages(path, &state->graph);

    return SUCCESS;
}
