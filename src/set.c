#include "../header/set.h"
#include <stdlib.h>
#include <string.h>

Set createSet() {
    Set s;

    s.pages = createLinkedList();
    s.size = 0;

    return s;
}

int insertPage(Set *set, Page page) {
    if (isInSet(set, page.url)) {
        return FAILURE;
    }

    insertLast(&set->pages, page);
    set->size++;

    return SUCCESS;
}

int deletePage(Set *set, const char *url) {
    Node *curr = set->pages.head;
    int idx = 0;

    while (curr != NULL) {
        if (strcmp(curr->data.url, url) == 0) {

            deleteAt(&set->pages, idx);
            set->size--;

            return SUCCESS;
        }

        curr = curr->next;
        idx++;
    }

    return NOT_FOUND;
}

Page *findPage(Set *set, const char *url) {
    Node *curr = set->pages.head;

    while (curr != NULL) {

        if (strcmp(curr->data.url, url) == 0) {
            return &(curr->data);
        }

        curr = curr->next;
    }

    return NULL;
}

Page *findPageById(Set *set, int id) {
    Node *curr = set->pages.head;

    while (curr != NULL) {

        if (curr->data.id == id) {
            return &(curr->data);
        }

        curr = curr->next;
    }

    return NULL;
}

int isInSet(Set *set, const char *url) {
    return (findPage(set, url) != NULL);
}

int updatePage(Set *set, const char *url, const char *newContent) {
    Page *p = findPage(set, url);

    if (p == NULL) {
        return NOT_FOUND;
    }

    strcpy(p->content, newContent);

    return SUCCESS;
}

int getSetSize(Set *set) {
    return set->size;
}

Page *getPageAtIndex(Set *set, int index) {
    Node *curr = set->pages.head;
    int i = 0;

    if (index < 0 || index >= set->size) {
        return NULL;
    }

    while (curr != NULL) {

        if (i == index) {
            return &(curr->data);
        }

        curr = curr->next;
        i++;
    }

    return NULL;
}

int getNextId(Set *set) {
    Node *curr = set->pages.head;
    int maxId = 0;

    while (curr != NULL) {

        if (curr->data.id > maxId) {
            maxId = curr->data.id;
        }

        curr = curr->next;
    }

    return maxId + 1;
}

void destroySet(Set *set) {

    while (!isLinkedListEmpty(set->pages)) {
        deleteFirst(&set->pages);
    }

    set->size = 0;
}
