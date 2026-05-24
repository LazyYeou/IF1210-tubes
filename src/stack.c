#include "../header/stack.h"
#include <string.h>

void initStack(Stack *stack){
    stack->top = -1;
}

int isStackEmpty(Stack *stack){
    return stack->top == -1;
}

int isStackFull(Stack *stack){
    return stack->top == MAX_WEB_PAGES - 1;
}

int stackSize(Stack *stack){
    return stack->top + 1;
}

int pushStack(Stack *stack, const char *url){
    if(isStackFull(stack)){
        return 0;
    }
    strcpy(stack->pages[++stack->top].url, url); 
    // stack->pages[++stack->top].url = url;
    return 1;
}

int popStack(Stack *stack, char *url){
    if(isStackEmpty(stack)){
        return 0;
    }
    strcpy(url, stack->pages[stack->top].url);
    stack->top--;
    return 1;
}

const char *peekStack(Stack *stack){
    if(isStackEmpty(stack)) return NULL;
    return stack->pages[stack->top].url;
}

void clearStack(Stack *stack){
    stack->top = -1;
}