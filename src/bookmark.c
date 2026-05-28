#include <stdio.h>
#include <string.h>
#include "../header/bookmark.h"

void add_bookmark(Map *bookmarks, const char *alias, const char *url) {
    if (mapContains(bookmarks, alias)) {
        printf("[ERROR] Alias '%s' is already used for another URL.\n", alias);
        return;
    }

    mapPut(bookmarks, alias, url);
    printf("[SUCCESS] Bookmark successfully added: %s -> %s\n", alias, url);
}

void view_bookmark(Map *bookmarks) {
    if (mapIsEmpty(bookmarks)) {
        printf("Bookmark list is empty.\n");
        return;
    }

    printf("\n=== BOOKMARK LIST ===\n");
    for (int i = 0; i < bookmarks->capacity; i++) {
        if (bookmarks->entries[i].used) {
            printf("- %s : %s\n", bookmarks->entries[i].key, bookmarks->entries[i].value);
        }
    }
    printf("=====================\n");
}

void delete_bookmark(Map *bookmarks, const char *alias) {
    if (mapRemove(bookmarks, alias)) {
        printf("[SUCCESS] Bookmark with alias '%s' successfully deleted.\n", alias);
    } else {
        printf("[ERROR] Alias '%s' not found in bookmark list.\n", alias);
    }
}
const char* open_bookmark(Map* bookmarks, const char *alias) {
    char *target_url = mapGet(bookmarks, alias);

    if (target_url == NULL) {
        printf("[ERROR] Bookmark with alias '%s' not found.\n", alias);
        return NULL;
    }

    printf("Alias found. Redirecting to %s...\n", target_url);
    return target_url;
}