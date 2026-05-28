#ifndef TAB_LIST_H
#define TAB_LIST_H

#include "types.h"
#include "tab.h"

/**
 * @brief Node structure for storing tab information in a linked list.
 */
typedef struct TabNode TabNode;

struct TabNode{
    Tab tab;
    TabNode *next;
    TabNode *prev;
    int size;
};

/**
 * @brief Doubly linked list representing the active tabs.
 */
typedef struct {
    TabNode *head;
    TabNode *tail;
    TabNode *current;
    int size;
    int capacity;
} TabList;

/**
 * @brief Initializes a TabList with a given capacity.
 * @param list Pointer to the TabList.
 * @param capacity Maximum number of tabs allowed.
 */
void tabListInit(TabList *list, int capacity);

/**
 * @brief Deinitializes and frees memory for the TabList.
 * @param list Pointer to the TabList.
 */
void tabListDeinit(TabList *list);

/**
 * @brief Appends a new tab node to the TabList.
 * @param list Pointer to the TabList.
 * @param node Pointer to the TabNode to append.
 * @return SUCCESS on success, FAILURE on failure.
 */
int tabListAppend(TabList *list, TabNode *node);

/**
 * @brief Removes the currently active tab from the list.
 * @param list Pointer to the TabList.
 * @return SUCCESS on success, FAILURE on failure.
 */
int tabListRemoveCurrent(TabList *list);

/**
 * @brief Moves the current active tab forward by a number of steps.
 * @param list Pointer to the TabList.
 * @param steps Number of steps to move forward.
 * @return SUCCESS on success, FAILURE on failure.
 */
int tabListNext(TabList *list, int steps);

/**
 * @brief Moves the current active tab backward by a number of steps.
 * @param list Pointer to the TabList.
 * @param steps Number of steps to move backward.
 * @return SUCCESS on success, FAILURE on failure.
 */
int tabListPrev(TabList *list, int steps);

#endif