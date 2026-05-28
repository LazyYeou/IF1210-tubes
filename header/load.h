#ifndef LOAD_H
#define LOAD_H

#include "web_engine.h"

/**
 * @brief Loads the entire application data from a specific folder.
 * @param folder The target folder path.
 * @param state Pointer to the application BrowserState.
 * @return SUCCESS on success, FAILURE if folder not found or load fails.
 */
int loadFromFolder(const char *folder, BrowserState *state);

#endif