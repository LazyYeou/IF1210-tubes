#ifndef TYPES_H
#define TYPES_H

#include "config.h"

/**
 * @brief Data structure representing a web page.
 */
typedef struct {
    int id;
    char url[MAX_URL_LEN];
    char content[MAX_CONTENT_LEN];
} WebPage;

/**
 * @brief Data structure representing a link between pages.
 */
typedef struct {
    int id;
    int source_id;
    int target_id;
} LinkedPage;

/**
 * @brief Data structure representing an active download.
 */
typedef struct {
    char url[MAX_URL_LEN];
    int total_ticks;
    int remaining_ticks;
} DownloadItem;

#endif