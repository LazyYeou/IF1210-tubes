#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "types.h"
#include "tab.h"

/**
 * @brief Membentuk struct PageNode untuk menyimpan informasi tab
 */
typedef struct TabNode TabNode;

struct TabNode{
    Tab tab;
    TabNode *next;
    TabNode *prev;
    int size;
};

/**
 * @brief LinkedList untuk menyimpan daftar tab aktif
 */
typedef struct {
    TabNode *head;
    TabNode *tail;
    TabNode *current;
    int size;
    int capacity;
} TabList;

void tabListInit(TabList *list, int capacity);
void tabListDeinit(TabList *list);

int tabListAppend(TabList *list, TabNode *node);

int tabListRemoveCurrent(TabList *list);

int tabListNext(TabList *list, int steps);

int tabListPrev(TabList *list, int steps);

#endif