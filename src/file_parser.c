#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/file_parser.h"
#include "../header/config.h"
#include "../header/web_engine.h"
#include "../header/input_validation.h"

// \n helper
void replace_newline_literal(char *str) {
    char *src = str;
    char *dst = str;
    while (*src) {
        if (*src == '\\' && *(src + 1) == 'n') {
            *dst++ = '\n';
            src += 2;
        } else {
            *dst++ = *src++;
        }
    }
    *dst = '\0';
}

int parseWebPages(const char *filename, Set *db) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("ERROR: Failed to open file %s\n", filename);
        return FAILURE;
    }

    char line[MAX_CONTENT_LEN + MAX_URL_LEN + 100];
    int is_first_line = 1;

    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        if (is_first_line && strstr(line, "id,web_url,content")) {
            is_first_line = 0;
            continue;
        }
        is_first_line = 0;

        WebPage page;
        
        char *first_comma = strchr(line, ',');
        if (!first_comma) continue;
        *first_comma = '\0';
        page.id = atoi(line);

        char *url_start = strchr(first_comma + 1, '\"');
        if (!url_start) continue;
        char *url_end = strchr(url_start + 1, '\"');
        if (!url_end) continue;
        
        int url_len = url_end - (url_start + 1);
        if (url_len >= MAX_URL_LEN) url_len = MAX_URL_LEN - 1;
        strncpy(page.url, url_start + 1, url_len);
        page.url[url_len] = '\0';

        // Validasi URL dari file
        if (!isValidUrl(page.url)) {
            printf("[WARNING] URL format invalid in CSV, skipping: %s\n", page.url);
            continue;
        }

        char *content_comma = strchr(url_end + 1, ',');
        if (!content_comma) continue;

        char *content_start = strchr(content_comma + 1, '\"');
        if (!content_start) continue;
        char *content_end = strrchr(content_start + 1, '\"');
        if (!content_end) continue;

        int content_len = content_end - (content_start + 1);
        if (content_len >= MAX_CONTENT_LEN) content_len = MAX_CONTENT_LEN - 1;
        strncpy(page.content, content_start + 1, content_len);
        page.content[content_len] = '\0';

        replace_newline_literal(page.content);
        setAdd(db, page);
    }

    fclose(file);
    return SUCCESS;
}

int parseLinkedPages(const char *filename, Matrix *graph) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("ERROR: Failed to open file %s\n", filename);
        return FAILURE;
    }

    char line[256];
    int max_id = 0;
    while (fgets(line, sizeof(line), file)) {
        line[strcspn(line, "\r\n")] = '\0';
        if (strlen(line) == 0) continue;

        char *id_edge_str = strtok(line, ",");
        char *id_src_str = strtok(NULL, ",");
        char *id_dst_str = strtok(NULL, ",");

        if (id_edge_str && id_src_str && id_dst_str) {
            int id_src = atoi(id_src_str);
            int id_dst = atoi(id_dst_str);

            matrixAddEdge(graph, id_src, id_dst);

            if (id_src > max_id) max_id = id_src;
            if (id_dst > max_id) max_id = id_dst;
        }
    }
    matrixUpdateNodeCount(graph, max_id);

    fclose(file);
    return SUCCESS;
}

int parseConfig(const char *filename, struct BrowserState *state) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        printf("ERROR: Failed to open file %s\n", filename);
        return FAILURE;
    }

    int c_lim, t_lim, d_lim, w_lim;
    if (fscanf(file, "%d %d %d %d", &c_lim, &t_lim, &d_lim, &w_lim) != 4) {
        fclose(file);
        return FAILURE;
    }

    setInit(&state->db, w_lim);
    matrixInit(&state->graph, w_lim);
    mapInit(&state->cache, c_lim);
    tabListInit(&state->tabs, t_lim);
    state->downloadQueue = createQueue(d_lim);

    int total_tabs, active_tab_idx;
    if (fscanf(file, "%d %d", &total_tabs, &active_tab_idx) != 2) {
        fclose(file);
        return FAILURE;
    }

    for (int i = 0; i < total_tabs; i++) {
        char tabName[MAX_TAB_NAME_LEN];
        int history_count, current_idx;
        
        if (fscanf(file, "%s %d %d", tabName, &history_count, &current_idx) != 3) {
            break;
        }
        
        TabNode *newNode = (TabNode*) malloc(sizeof(TabNode));
        newNode->tab = tabCreate(tabName, MAX_HISTORY_PER_TAB);
        char tempForwardUrls[MAX_WEB_PAGES][MAX_URL_LEN];
        int tempForwardCount = 0;

        for (int j = 1; j <= history_count; j++) {
            char url[MAX_URL_LEN];
            if (fscanf(file, "%s", url) != 1) break;

            if (!isValidUrl(url)) {
                printf("[WARNING] Invalid history URL skipping: %s\n", url);
                continue;
            }

            if (j < current_idx) {
                pushStack(&newNode->tab.backStack, url);
            } 
            else if (j == current_idx) {
                strncpy(newNode->tab.url, url, MAX_URL_LEN - 1);
                newNode->tab.url[MAX_URL_LEN - 1] = '\0';
                newNode->tab.isOpenPage = 1;
            } 
            else {
                strncpy(tempForwardUrls[tempForwardCount], url, MAX_URL_LEN - 1);
                tempForwardUrls[tempForwardCount][MAX_URL_LEN - 1] = '\0';
                tempForwardCount++;
            }
        }
    
        for (int j = tempForwardCount - 1; j >= 0; j--) {
            pushStack(&newNode->tab.forwardStack, tempForwardUrls[j]);
        }    
        tabListAppend(&state->tabs, newNode);
    }

    state->tabs.current = state->tabs.head;
    for (int i = 1; i < active_tab_idx; i++) {
        if (state->tabs.current != NULL && state->tabs.current->next != NULL) {
            state->tabs.current = state->tabs.current->next;
        }
    }

    fclose(file);
    return SUCCESS;
}
