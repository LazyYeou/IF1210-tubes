#include "../header/tab.h"
#include "../header/list.h"
#include <stdio.h>
#include <string.h>

Tab tabCreate(const char *name, int stackCapacity){
    Tab tab;
    strcpy(tab.name, name);
    tab.isOpenPage = 0;
    tab.url[0] = '\0';
    initStack(&tab.backStack, stackCapacity);
    initStack(&tab.forwardStack, stackCapacity);
    return tab;
}

void tabDeinit(Tab *tab) {
    deinitStack(&tab->backStack);
    deinitStack(&tab->forwardStack);
}

void tabOpenPage(Tab *tab, const char *url){
    if(strlen(tab->url) > 0){
        pushStack(&tab->backStack, tab->url);
    }
    clearStack(&tab->forwardStack);
    strncpy(tab->url, url, MAX_URL_LEN - 1);
    tab->url[MAX_URL_LEN - 1] = '\0';
    tab->isOpenPage = 1;
}

int tabBackward(Tab *tab){
    if(isStackEmpty(&tab->backStack)){
        printf("TIDAK BISA BACKWARD\n");
        return FAILURE;
    }

    pushStack(&tab->forwardStack, tab->url);
    popStack(&tab->backStack, tab->url);
    return SUCCESS;
}

int tabForward(Tab *tab){
    if(isStackEmpty(&tab->forwardStack)){
        printf("TIDAK BISA FORWARD\n");
        return FAILURE;
    }

    pushStack(&tab->backStack, tab->url );
    popStack(&tab->forwardStack, tab->url);
    return SUCCESS;
}

void getTabHistory(Tab *tab){
    int index = 0;

    // 1. Back stack (dari elemen terbawah/0 ke elemen teratas/top)
    for (int i = 0; i <= tab->backStack.top; i++) {
        printf("[%d] %s\n", index++, tab->backStack.pages[i].url);
    }

    // 2. Current URL
    if (strlen(tab->url) > 0) {
        printf("[%d] %s <- YOU ARE HERE\n", index++, tab->url);
    } else {
        printf("[%d] KOSONG <- YOU ARE HERE\n", index++);
    }

    // 3. Forward stack (dari elemen teratas/top turun ke elemen terbawah/0)
    for (int i = tab->forwardStack.top; i >= 0; i--) {
        printf("[%d] %s\n", index++, tab->forwardStack.pages[i].url);
    }
}
