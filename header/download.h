#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include "queue.h"
#include "set.h"

/**
 * @brief Adds a URL to the download queue.
 * @param queue Pointer to the download Queue.
 * @param pages Pointer to the Set of existing pages.
 * @param url The URL to download.
 * @return SUCCESS on success, FAILURE on failure.
 */
int download_add(Queue *queue, Set *pages, const char *url);

/**
 * @brief Processes one tick in the download queue.
 * @param queue Pointer to the download Queue.
 * @param pages Pointer to the Set of existing pages.
 * @return SUCCESS on successful tick process, FAILURE otherwise.
 */
int download_tick(Queue *queue, Set *pages);

/**
 * @brief Writes the downloaded content of a URL to a file.
 * @param url The URL that was downloaded.
 * @param content The content string to write.
 */
void download_write_file(const char *url, const char *content);

/**
 * @brief Displays the current status of the download queue.
 * @param queue Pointer to the download Queue.
 */
void download_display(Queue *queue);

#endif