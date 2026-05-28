#ifndef STACK_H
#define STACK_H

#include "config.h"
#include "types.h"

/**
 * @brief Stack structure for storing URL navigation history (back/forward).
 */
typedef struct {
    WebPage *pages;
    int top;  
    int capacity;
} Stack;

/**
 * @brief Initializes a dynamically allocated Stack.
 * @param stack Pointer to the Stack.
 * @param capacity Maximum capacity for the Stack.
 */
void initStack(Stack *stack, int capacity);

/**
 * @brief Frees the memory used by a Stack.
 * @param stack Pointer to the Stack.
 */
void deinitStack(Stack *stack);

/**
 * @brief Checks if the Stack is empty.
 * @param stack Pointer to the Stack.
 * @return SUCCESS if empty, FAILURE otherwise.
 */
int isStackEmpty(Stack *stack);

/**
 * @brief Checks if the Stack is full.
 * @param stack Pointer to the Stack.
 * @return SUCCESS if full, FAILURE otherwise.
 */
int isStackFull(Stack *stack);

/**
 * @brief Gets the number of elements in the Stack.
 * @param stack Pointer to the Stack.
 * @return Element count.
 */
int stackSize(Stack *stack);

/**
 * @brief Pushes a new URL into the Stack, provided it is not full.
 * @param stack Pointer to the Stack.
 * @param url The URL string to push.
 * @return SUCCESS on success, FAILURE if full.
 */
int pushStack(Stack *stack, const char *url);

/**
 * @brief Pops the top URL from the Stack.
 * @param stack Pointer to the Stack.
 * @param url Buffer to store the popped URL.
 * @return SUCCESS on success, FAILURE if empty.
 */
int popStack(Stack *stack, char *url);

/**
 * @brief Retrieves the top URL string from the Stack without modifying it.
 * @param stack Pointer to the Stack.
 * @return Pointer to the URL string, or NULL if empty.
 */
const char *peekStack(Stack *stack);

/**
 * @brief Clears all elements from the Stack.
 * @param stack Pointer to the Stack.
 */
void clearStack(Stack *stack);

/**
 * @brief Removes all occurrences of a specific URL from the Stack.
 * @param s Pointer to the Stack.
 * @param url The URL string to remove.
 */
void stackPurge(Stack *s, const char *url);

/**
 * @brief Removes any entries in the Stack that have empty URLs by shifting.
 * @param s Pointer to the Stack.
 */
void stackPurgeEmpty(Stack *s);

#endif