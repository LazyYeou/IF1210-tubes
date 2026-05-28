#ifndef CONFIG_H
#define CONFIG_H

/**
 * @brief Cache capacity configuration.
 */
#define CACHE_MAX_AMOUNT 10

/**
 * @brief Tab system capacity configuration.
 */
#define TABS_MAX_AMOUNT 12
#define DOWNLOAD_MAX_AMOUNT 8
#define MAX_WEB_PAGES 100
#define MAX_HISTORY_PER_TAB 100
#define MAX_BOOKMARK 10

#define MAX_URL_LEN 256
#define MAX_CONTENT_LEN 8192
#define MAX_TAB_NAME_LEN 16
#define MAX_SEARCH_RESULTS 50
#define MAX_DIR_LEN 1024
#define MAX_PATH_LEN 2084
#define MAX_CMD_LEN 20448

#define LCG_SEED 1234512
#define LCG_INCREMENT 11035152
#define LCG_MULTIPLIER 1664525
#define LCG_MODULUS 12312512

#define SUCCESS 1
#define FAILURE 0
#define NOT_FOUND -1

#endif