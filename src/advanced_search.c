#include <stdio.h>
#include <string.h>
#include "../header/advanced_search.h"
#include "../header/config.h"

char toLower(char c) {
    if (c >= 'A' && c <= 'Z') {
        return c + 32;
    }
    return c;
}

int isSubstringCI(const char *text, const char *query) {
    if (query[0] == '\0') return SUCCESS;
    if (text == NULL) return FAILURE;

    for (int i = 0; text[i] != '\0'; i++) {
        int j = 0;
        
        while (text[i + j] != '\0' && query[j] != '\0' && 
               toLower(text[i + j]) == toLower(query[j])) {
            j++;
        }
        
        if (query[j] == '\0') {
            return SUCCESS;
        }
    }
    return FAILURE;
}

void advanced_search_pages(const Set *s, const char *query) {
    int count = 0;

    printf("Search result(s) for \"%s\":\n", query);

    for (int i = 0; i < s->size; i++) {
        if (isSubstringCI(s->data[i].url, query) || isSubstringCI(s->data[i].content, query)) {
            count++;
            printf("- %s\n", s->data[i].url);
        }
    }

    if (count == 0) {
        printf("No results found.\n");
    }
}