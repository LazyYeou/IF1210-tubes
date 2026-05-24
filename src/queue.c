#include "../header/queue.h"
#include <string.h>

Queue createQueue(void) {
    Queue q;
    q.front = 0;
    q.rear  = 0;
    q.count = 0;
    memset(q.items, 0, sizeof(q.items));
    return q;
}

int enqueue(Queue *queue, DownloadItem item) {
    if (queue->count >= DOWNLOAD_MAX_AMOUNT) {
        return FAILURE;
    }
    queue->items[queue->rear] = item;
    queue->rear = (queue->rear + 1) % DOWNLOAD_MAX_AMOUNT;
    queue->count++;
    return SUCCESS;
}

int dequeue(Queue *queue, DownloadItem *outItem) {
    if (queue->count == 0) {
        return FAILURE;
    }
    *outItem = queue->items[queue->front];
    queue->front = (queue->front + 1) % DOWNLOAD_MAX_AMOUNT;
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
    return queue->count >= DOWNLOAD_MAX_AMOUNT;
}

int queueSize(Queue *queue) {
    return queue->count;
}