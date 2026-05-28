#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"

/**
 * @brief Circular queue structure for holding DownloadItem entries.
 */
typedef struct {
    DownloadItem *items;
    int front;
    int rear;
    int count;
    int capacity;
} Queue;

/**
 * @brief Creates a dynamically allocated empty Queue.
 * @param capacity The maximum capacity for the Queue.
 * @return The created Queue.
 */
Queue createQueue(int capacity);

/**
 * @brief Frees the memory used by a Queue.
 * @param queue Pointer to the Queue.
 */
void queueDeinit(Queue *queue);

/**
 * @brief Adds an item to the rear of the Queue.
 * @param queue Pointer to the Queue.
 * @param item The DownloadItem to enqueue.
 * @return SUCCESS on success, FAILURE if full.
 */
int enqueue(Queue *queue, DownloadItem item);

/**
 * @brief Removes and retrieves an item from the front of the Queue.
 * @param queue Pointer to the Queue.
 * @param outItem Pointer to store the dequeued item.
 * @return SUCCESS on success, FAILURE if empty.
 */
int dequeue(Queue *queue, DownloadItem *outItem);

/**
 * @brief Get a pointer to the front item without dequeuing.
 * @param queue Pointer to the Queue.
 * @return Pointer to the front item, or NULL if empty.
 */
DownloadItem *peekFront(Queue *queue);

/**
 * @brief Decrements the ticks remaining for the front item.
 * @param queue Pointer to the Queue.
 * @return The remaining ticks, or -1 if empty.
 */
int decrementFrontTick(Queue *queue);

/**
 * @brief Checks if the Queue is empty.
 * @param queue Pointer to the Queue.
 * @return SUCCESS if empty, FAILURE otherwise.
 */
int isQueueEmpty(Queue *queue);

/**
 * @brief Checks if the Queue is full.
 * @param queue Pointer to the Queue.
 * @return SUCCESS if full, FAILURE otherwise.
 */
int isQueueFull(Queue *queue);

/**
 * @brief Gets the current size of the Queue.
 * @param queue Pointer to the Queue.
 * @return The number of elements in the Queue.
 */
int queueSize(Queue *queue);

#endif