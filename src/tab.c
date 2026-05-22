#include "../header/tab.h"
#include <stdio.h>
#include <string.h>

Tab tabCreate(const char *name){
    // Tab *tab = (Tab*)malloc(sizeof(Tab));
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
