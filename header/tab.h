#ifndef TAB_H
#define TAB_H

#include "../header/stack.h"
#include "config.h"

/**
 * @brief Tab structure storing back/forward histories and current state.
 */
typedef struct {
    char name[MAX_TAB_NAME_LEN];
    Stack backStack;
    Stack forwardStack;
    char url[MAX_URL_LEN];
    int isOpenPage;
} Tab;

/**
 * @brief Creates a new Tab with dynamically allocated stacks.
 * @param name The display name for the Tab.
 * @param stackCapacity The maximum stack capacity.
 * @return The initialized Tab instance.
 */
Tab tabCreate(const char *name, int stackCapacity);

/**
 * @brief Frees internal stack resources of a Tab.
 * @param tab Pointer to the Tab.
 */
void tabDeinit(Tab *tab);

/**
 * @brief Opens a new page URL in the specified Tab.
 * @param tab Pointer to the Tab.
 * @param url The target URL string.
 */
void tabOpenPage(Tab *tab, const char *url);

/**
 * @brief Navigates the Tab backwards in history.
 * @param tab Pointer to the Tab.
 * @return SUCCESS on success, FAILURE if backStack is empty.
 */
int tabBackward(Tab *tab);

/**
 * @brief Navigates the Tab forwards in history.
 * @param tab Pointer to the Tab.
 * @return SUCCESS on success, FAILURE if forwardStack is empty.
 */
int tabForward(Tab *tab);

/**
 * @brief Retrieves the total size of the Tab history.
 * @param tab Pointer to the Tab.
 * @return Size count.
 */
int tabGetHistorySize(Tab *tab);

/**
 * @brief Prints or processes the history of a given Tab.
 * @param tab Pointer to the Tab.
 */
void getTabHistory(Tab *tab);

#endif