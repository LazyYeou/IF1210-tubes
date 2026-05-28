#include "../header/stack.h"
#include <string.h>
#include <stdlib.h>
#include "../header/config.h"

void initStack(Stack *stack, int capacity){
    stack->top = -1;
    stack->capacity = capacity;
    if (capacity > 0) {
        stack->pages = (WebPage*) malloc(capacity * sizeof(WebPage));
    } else {
        stack->pages = NULL;
    }
}

void deinitStack(Stack *stack) {
    if (stack->pages != NULL) {
        free(stack->pages);
        stack->pages = NULL;
    }
    stack->top = -1;
    stack->capacity = 0;
}

int isStackEmpty(Stack *stack){
    return stack->top == -1;
}

int isStackFull(Stack *stack){
    return stack->top == stack->capacity - 1;
}

int stackSize(Stack *stack){
    return stack->top + 1;
}

int pushStack(Stack *stack, const char *url){
    if(isStackFull(stack)){
        return FAILURE;
    }
    strcpy(stack->pages[++stack->top].url, url); 
    // stack->pages[++stack->top].url = url;
    return SUCCESS;
}

int popStack(Stack *stack, char *url){
    if(isStackEmpty(stack)){
        return FAILURE;
    }
    strcpy(url, stack->pages[stack->top].url);
    stack->top--;
    return SUCCESS;
}

const char *peekStack(Stack *stack){
    if(isStackEmpty(stack)) return NULL;
    return stack->pages[stack->top].url;
}

void clearStack(Stack *stack){
    stack->top = -1;
}

void stackPurge(Stack *s, const char *url) {
    if (isStackEmpty(s)) return;

    int write_idx = 0;
    for (int read_idx = 0; read_idx <= s->top; read_idx++) {
        if (strcmp(s->pages[read_idx].url, url) != 0) {
            if (write_idx != read_idx) {
                s->pages[write_idx] = s->pages[read_idx];
            }
            write_idx++;
        }
    }
    s->top = write_idx - 1;
}

void stackPurgeEmpty(Stack *s) {
    if (isStackEmpty(s)) return;

    int write_idx = 0;
    for (int read_idx = 0; read_idx <= s->top; read_idx++) {
        if (strlen(s->pages[read_idx].url) > 0) {
            if (write_idx != read_idx) {
                s->pages[write_idx] = s->pages[read_idx];
            }
            write_idx++;
        }
    }
    s->top = write_idx - 1;
}
