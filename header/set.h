#ifndef SET_H
#define SET_H

#include "types.h"

typedef struct {
    WebPage pages[MAX_WEB_PAGES];
    int count;
} Set;

void setInit(Set *s);

int setAdd(Set *s, WebPage page);

WebPage* setFind(Set *s, int id);

int setRemove(Set *s, const char *url);
 
int setContains(Set *s, const char *url);
 
WebPage *setGet(Set *s, int index);
 
int setSize(Set *s);

int setIsFull(Set *s);
 
int setIsEmpty(Set *s);
 
#endif