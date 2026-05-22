#include "../header/tab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

Tab tabCreate(const char *name){
    Tab *tab = (Tab*)malloc(sizeof(Tab));
    strcpy(tab->name, name);
    initStack(&tab->backStack);
    initStack(&tab->forwardStack);
    return *tab;
}

const char *tabBackward(Tab *tab){
    if(isStackEmpty(&tab->backStack)){
        printf("TIDAK BISA BACKWARD\n");
        return "";
    }

    pushStack(&tab->forwardStack, &tab->url);
    popStack(&tab->backStack, &tab->url)
}

const char *tabForward(Tab *tab){
    if(isStackEmpty(&tab->forwardStack)){
        printf("TIDAK BISA FORWARD\n");
        return "";
    }

    pushStack(&tab->backStack, &tab->url );
    popStack(&tab->forwardStack, &tab->url);
}
