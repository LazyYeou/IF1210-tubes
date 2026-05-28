#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../header/save.h"
#include "../header/config.h"

int folderExists(const char *path) {
    char command[MAX_CMD_LEN];
    char cleanPath[MAX_DIR_LEN];
    strncpy(cleanPath, path, sizeof(cleanPath)-1);
    cleanPath[sizeof(cleanPath)-1] = '\0';
    size_t len = strlen(cleanPath);
    if (len > 0 && (cleanPath[len-1] == '/' || cleanPath[len-1] == '\\')) {
        cleanPath[len-1] = '\0';
    }

    snprintf(command, sizeof(command), "test -d \"%s\"", cleanPath);
    if (system(command) == 0) {
        return SUCCESS;
    }
    return FAILURE;
}

int createFolder(const char *path) {
    char command[MAX_CMD_LEN];
    char cleanPath[MAX_DIR_LEN];
    strncpy(cleanPath, path, sizeof(cleanPath)-1);
    cleanPath[sizeof(cleanPath)-1] = '\0';
    size_t len = strlen(cleanPath);
    if (len > 0 && (cleanPath[len-1] == '/' || cleanPath[len-1] == '\\')) {
        cleanPath[len-1] = '\0';
    }

    snprintf(command, sizeof(command), "mkdir -p \"%s\"", cleanPath);
    return (system(command) == 0) ? SUCCESS : FAILURE;
}

// Helper for \n
static void escapeNewlines(const char *src, char *dst, int max_len) {
    int j = 0;
    for (int i = 0; src[i] != '\0' && j < max_len - 2; i++) {
        if (src[i] == '\n') {
            dst[j++] = '\\';
            dst[j++] = 'n';
        } else {
            dst[j++] = src[i];
        }
    }
    dst[j] = '\0';
}

int saveState(const char *folder, BrowserState *state) {
    char path[MAX_PATH_LEN];
    FILE *f;

    char baseDir[MAX_DIR_LEN];
    strncpy(baseDir, folder, sizeof(baseDir)-1);
    baseDir[sizeof(baseDir)-1] = '\0';
    size_t blen = strlen(baseDir);
    if (blen > 0 && baseDir[blen-1] != '/' && baseDir[blen-1] != '\\') {
        strncat(baseDir, "/", sizeof(baseDir) - blen - 1);
    }

    //web_pages.csv
    snprintf(path, sizeof(path), "%sweb_pages.csv", baseDir);
    f = fopen(path, "w");
    if (!f) return FAILURE;

    fprintf(f, "id,web_url,content\n");
    for (int i = 0; i < state->db.size; i++) {
        WebPage *p = &state->db.data[i];
        char escapedContent[MAX_CONTENT_LEN * 2]; 
        escapeNewlines(p->content, escapedContent, sizeof(escapedContent));
        fprintf(f, "%d,\"%s\",\"%s\"\n", p->id, p->url, escapedContent);
    }
    fclose(f);

    //linked_pages.csv
    snprintf(path, sizeof(path), "%slinked_pages.csv", baseDir);
    f = fopen(path, "w");
    if (!f) return FAILURE;

    int edge_id = 0;
    for (int i = 0; i < state->graph.capacity; i++) {
        for (int j = 0; j < state->graph.capacity; j++) {
            if (state->graph.data[i][j] == 1) {
                fprintf(f, "%d,%d,%d\n", edge_id++, i, j);
            }
        }
    }
    fclose(f);

    // config.txt 
    snprintf(path, sizeof(path), "%sconfig.txt", baseDir);
    f = fopen(path, "w");
    if (!f) return FAILURE;

    // capacity 
    fprintf(f, "%d %d %d %d %d\n", 
            state->cache.capacity, 
            state->tabs.capacity, 
            state->downloadQueue.capacity, 
            state->db.capacity,
            state->bookmarks.capacity);

    //tab info handler
    int active_tab_idx = 1;
    TabNode *curr = state->tabs.head;
    while (curr != NULL && curr != state->tabs.current) {
        active_tab_idx++;
        curr = curr->next;
    }
    fprintf(f, "%d %d\n", state->tabs.size, active_tab_idx);

    //  tab data handler
    curr = state->tabs.head;
    while (curr != NULL) {
        Tab *t = &curr->tab;
        
        int history_count = (t->backStack.top + 1) + 1 + (t->forwardStack.top + 1);
        int current_history_idx = (t->backStack.top + 1) + 1;

        fprintf(f, "%s %d %d\n", t->name, history_count, current_history_idx);

        // url list handler
        for (int i = 0; i <= t->backStack.top; i++) {
            fprintf(f, "%s ", t->backStack.pages[i].url);
        }
        fprintf(f, "%s", t->url);
        for (int i = t->forwardStack.top; i >= 0; i--) {
            fprintf(f, " %s", t->forwardStack.pages[i].url);
        }
        fprintf(f, "\n");

        curr = curr->next;
    }

    // bookmark handler
    int active_bookmarks = 0;
    for (int i = 0; i < state->bookmarks.capacity; i++) {
        if (state->bookmarks.entries[i].used) {
            active_bookmarks++;
        }
    }
    
    fprintf(f, "%d\n", active_bookmarks);

    for (int i = 0; i < state->bookmarks.capacity; i++) {
        if (state->bookmarks.entries[i].used) {
            fprintf(f, "%s %s\n", state->bookmarks.entries[i].key, state->bookmarks.entries[i].value);
        }
    }

    fclose(f);

    return SUCCESS;
}
