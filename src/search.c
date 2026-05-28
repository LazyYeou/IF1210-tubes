#include "../header/search.h"
#include <stdio.h>
#include <string.h>

void search_pages(const Set *s, const char *query) {
    int query_len = strlen(query);
    int count = 0;

    printf("Search results for \"%s\":\n", query);

    for (int i = 0; i < s->size; i++) {
        if (count >= MAX_SEARCH_RESULTS) {
            break;
        }
        if (strncmp(s->data[i].url, query, query_len) == 0) {
            count++;
            printf("%d. %s\n", count, s->data[i].url);
        }
    }

    if (count == 0) {
        printf("No results found.\n");
    } else {
        printf("%d result(s) found.\n", count);
    }
}