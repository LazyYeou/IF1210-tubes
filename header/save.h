#ifndef SAVE_H
#define SAVE_H

#include "web_engine.h"

/**
 * @brief Checks whether a folder exists.
 * @param path The path to the folder.
 * @return SUCCESS if it exists, FAILURE otherwise.
 */
int folderExists(const char *path);

/**
 * @brief Creates a new folder.
 * @param path The path to the folder.
 * @return SUCCESS on success, FAILURE on failure.
 */
int createFolder(const char *path);

/**
 * @brief Saves the entire application state to a specified folder.
 * @param folder The folder path (should end with '/').
 * @param state Pointer to the BrowserState.
 * @return SUCCESS on success, FAILURE on failure.
 */
int saveState(const char *folder, BrowserState *state);

#endif