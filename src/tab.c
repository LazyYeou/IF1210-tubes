#include "../header/tab.h"
#include "../header/list.h"
#include <stdio.h>
#include <string.h>

Tab tabCreate(const char *name){
    Tab tab;
    strcpy(tab.name, name);
    tab.isOpenPage = 0;
    tab.url[0] = '\0';
    initStack(&tab.backStack);
    initStack(&tab.forwardStack);
    return tab;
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
    char history[MAX_HISTORY_PER_TAB][MAX_URL_LEN];
    Stack temp_stack;
    
    while(tab->backStack.top != -1){
        pushStack(&temp_stack, tab->backStack.pages[tab->backStack.top].url);
        tab->backStack.top--;
    }

    while(temp_stack.top != -1){
        printf("%s\n", temp_stack.pages[temp_stack.top].url);
        temp_stack.top--;
    }

    if(tab->isOpenPage){
        printf("%s -> Current Tab\n", tab->url);
    }

    while(tab->forwardStack.top != -1){
        printf("%s\n", tab->forwardStack.pages[tab->forwardStack.top].url);
        tab->forwardStack.top--;
    }
}
