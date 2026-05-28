#ifndef FILE_PARSER_H
#define FILE_PARSER_H

#include "set.h"
#include "matrix.h"
#include "tab_list.h"

/**
 * @brief Parses web_pages.csv and populates the Database Set.
 * @param filename The path to web_pages.csv.
 * @param db Pointer to the initialized Set.
 * @return SUCCESS on success, FAILURE if the file fails to open.
 */
int parseWebPages(const char *filename, Set *db);

/**
 * @brief Parses linked_pages.csv and builds the link graph in the Matrix.
 * @param filename The path to linked_pages.csv.
 * @param graph Pointer to the initialized Matrix.
 * @return SUCCESS on success, FAILURE if the file fails to open.
 */
int parseLinkedPages(const char *filename, Matrix *graph);

// Forward declaration to avoid circular dependency
struct BrowserState;

/**
 * @brief Parses config.txt to configure program limits and restore tab history.
 * @param filename The path to config.txt.
 * @param state Pointer to the main BrowserState struct.
 * @return SUCCESS on success, FAILURE if the file fails to open.
 */
int parseConfig(const char *filename, struct BrowserState *state);

#endif