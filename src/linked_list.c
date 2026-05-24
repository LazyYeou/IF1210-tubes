#include <stdio.h>
#include <stdlib.h>
#include "../header/linked_list.h"
#include "../header/config.h"


void tabListInit(TabList *list){
    list->size = 0;
    list->current = NULL;
    list->head = NULL;
    list->tail = NULL;
}

int tabListAppend(TabList *list, TabNode *node){
    if (list->size == TABS_MAX_AMOUNT){
        printf("TIDAK BISA MENAMBAHKAN, JUMLAH TAB SUDAH MAX");
        return FAILURE;
    }

    node->prev = NULL;
    node->next = NULL;

    if(list->size == 0){
        list->head = node;
        list->tail = node;
        list->current = node;
    } else {
        list->tail->next = node;
        node->prev = list->tail;
        node->next = NULL;
        list->tail = node;
    }
    list->size++;
    return SUCCESS;
}

int tabListRemoveCurrent(TabList *list){
    if (list->size == 1){
        printf("JUMLAH TAB 1 TIDAK BISA MENGHAPUS");
        return FAILURE;
    } else if (list->size <= 0) {
        printf("TIDAK ADA TAB YANG BISA DIHAPUS");
        return FAILURE;
    }
    
    TabNode *currentNode = list->current;
    if (currentNode == list->head){
        list->current = currentNode->next;
        list->head = currentNode->next;
        list->head->prev = NULL;
        currentNode->next = NULL;
        currentNode->prev = NULL;
    } else if(currentNode == list->tail){
        list->current = currentNode->prev;
        list->tail = currentNode->prev;
        list->tail->next = NULL;
        currentNode->next = NULL;
        currentNode->prev = NULL;
    } else {
        list->current = currentNode->next;
        currentNode->prev->next = currentNode->next;
        currentNode->next->prev = currentNode ->prev;
        free(currentNode);
    }
    list->size--;
    return SUCCESS;
}

int tabListNext(TabList *list, int steps){
    if(list->size == 0){
        return FAILURE;
    }
    TabNode *currentNode = list->current;
    for (int i = 0; i < steps; i++){
        if (currentNode->next == NULL){
            return FAILURE;
        }
        currentNode = currentNode->next;
    }
    list->current = currentNode;
    return SUCCESS;
}

int tabListPrev(TabList *list, int steps){
    if(list->size == 0){
        return FAILURE;
    }
    TabNode *currentNode = list->current;
    for (int i = 0; i < steps; i++){
        if (currentNode->prev == NULL){
            return FAILURE;
        }
        currentNode = currentNode->prev;
    }
    list->current = currentNode;
    return SUCCESS;
}