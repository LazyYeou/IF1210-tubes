#include "../header/set.h"
#include <string.h>
#include <stdlib.h>
#include "../header/config.h"

void setInit(Set *s, int capacity) {
    s->capacity = capacity;
    s->size = 0;
    if (capacity > 0) {
        s->data = (WebPage*) malloc(capacity * sizeof(WebPage));
    } else {
        s->data = NULL;
    }
}

void setDeinit(Set *s) {
    if (s->data != NULL) {
        free(s->data);
        s->data = NULL;
    }
    s->capacity = 0;
    s->size = 0;
}

int setAdd(Set *s, WebPage page) {
    if (s->size >= s->capacity) {
        return FAILURE;
    }
    if (setContains(s, page.url)) {
        return FAILURE;
    }
    s->data[s->size] = page;
    s->size++;
    return SUCCESS;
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

WebPage *setFindById(Set *s, int id) {
    int i;
    for (i = 0; i < s->size; i++) {
        if (s->data[i].id == id) {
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
        return FAILURE;
    }
    for (i = found_index; i < s->size - 1; i++) {
        s->data[i] = s->data[i + 1];
    }
    s->size--;
    return SUCCESS;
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
    return s->size >= s->capacity;
}

int setIsEmpty(Set *s) {
    return s->size == 0;
}