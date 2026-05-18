#include "../header/set.h"
#include <string.h>

void setInit(Set *s) {
    s->size = 0;
}

int setAdd(Set *s, WebPage page) {
    if (s->size >= MAX_WEB_PAGES) {
        return 0;
    }
    if (setContains(s, page.url)) {
        return 0;
    }
    s->data[s->size] = page;
    s->size++;
    return 1;
}

WebPage *setFind(Set *s, const char *url) {
    int i;
    for (i = 0; i < s->size; i++) {
        if (strcmp(s->data[i].url, url) == 0) {
            return &s->data[i];
        }
    }
    return NULL;
}

int setRemove(Set *s, const char *url) {
    int i;
    int found_index = -1;
    for (i = 0; i < s->size; i++) {
        if (strcmp(s->data[i].url, url) == 0) {
            found_index = i;
            break;
        }
    }
    if (found_index == -1) {
        return 0;
    }
    for (i = found_index; i < s->size - 1; i++) {
        s->data[i] = s->data[i + 1];
    }
    s->size--;
    return 1;
}

int setContains(Set *s, const char *url) {
    return setFind(s, url) != NULL;
}

WebPage *setGet(Set *s, int index) {
    if (index < 0 || index >= s->size) {
        return NULL;
    }
    return &s->data[index];
}

int setSize(Set *s) {
    return s->size;
}

int setIsFull(Set *s) {
    return s->size >= MAX_WEB_PAGES;
}

int setIsEmpty(Set *s) {
    return s->size == 0;
}