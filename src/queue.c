#include "../header/queue.h"
#include <string.h>
#include <stdlib.h>

Queue createQueue(int capacity) {
    Queue q;
    q.front = 0;
    q.rear  = 0;
    q.count = 0;
    q.capacity = capacity;
    if (capacity > 0) {
        q.items = (DownloadItem*) malloc(capacity * sizeof(DownloadItem));
    } else {
        q.items = NULL;
    }
    return q;
}

void queueDeinit(Queue *queue) {
    if (queue->items != NULL) {
        free(queue->items);
        queue->items = NULL;
    }
    queue->front = 0;
    queue->rear = 0;
    queue->count = 0;
    queue->capacity = 0;
}

int enqueue(Queue *queue, DownloadItem item) {
    if (queue->count >= queue->capacity) {
        return FAILURE;
    }
    queue->items[queue->rear] = item;
    queue->rear = (queue->rear + 1) % queue->capacity;
    queue->count++;
    return SUCCESS;
}

int dequeue(Queue *queue, DownloadItem *outItem) {
    if (queue->count == 0) {
        return FAILURE;
    }
    *outItem = queue->items[queue->front];
    queue->front = (queue->front + 1) % queue->capacity;
    queue->count--;
    return SUCCESS;
}

DownloadItem *peekFront(Queue *queue) {
    if (queue->count == 0) {
        return NULL;
    }
    return &queue->items[queue->front];
}

int decrementFrontTick(Queue *queue) {
    if (queue->count == 0) {
        return -1;
    }
    queue->items[queue->front].remaining_ticks--;
    return queue->items[queue->front].remaining_ticks;
}

int isQueueEmpty(Queue *queue) {
    return queue->count == 0;
}

int isQueueFull(Queue *queue) {
    return queue->count >= queue->capacity;
}

int queueSize(Queue *queue) {
    return queue->count;
}