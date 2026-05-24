#ifndef QUEUE_H
#define QUEUE_H

#include "types.h"

/*
 * Struct: Queue
 * Circular queue of DownloadItem, kapasitas DOWNLOAD_MAX_AMOUNT
 */
typedef struct {
    DownloadItem *items;
    int          front;  /* index elemen terdepan */
    int          rear;   /* index slot kosong berikutnya */
    int          count;  /* jumlah elemen saat ini */
    int          capacity;
} Queue;

/* --- Operasi Queue --- */

/*
 * createQueue
 * Input  : capacity
 * Output : Queue kosong dengan alokasi memori dinamis
 */
Queue createQueue(int capacity);

/*
 * queueDeinit
 * Efek   : membebaskan memori yang digunakan oleh Queue
 */
void queueDeinit(Queue *queue);

/*
 * enqueue
 * Input  : queue*, item yang ditambahkan
 * Output : SUCCESS / FAILURE (jika penuh)
 * Efek   : item ditambahkan di belakang antrian
 */
int enqueue(Queue *queue, DownloadItem item);

/*
 * dequeue
 * Input  : queue*, buffer output untuk item yang dikeluarkan
 * Output : SUCCESS / FAILURE (jika kosong)
 * Efek   : mengisi outItem dengan elemen terdepan lalu geser front
 */
int dequeue(Queue *queue, DownloadItem *outItem);

/*
 * peekFront
 * Input  : queue*
 * Output : pointer ke DownloadItem terdepan, NULL jika kosong
 *          (tidak mengubah queue)
 */
DownloadItem *peekFront(Queue *queue);

/*
 * decrementFrontTick
 * Input  : queue*
 * Output : sisa ticks setelah dikurangi 1 (-1 jika queue kosong)
 * Efek   : mengurangi ticks_remaining elemen terdepan sebanyak 1
 *          dipanggil saat command 'tick'
 */
int decrementFrontTick(Queue *queue);

/*
 * isQueueEmpty
 * Output : 1 jika count == 0
 */
int isQueueEmpty(Queue *queue);

/*
 * isQueueFull
 * Output : 1 jika count == DOWNLOAD_MAX_AMOUNT
 */
int isQueueFull(Queue *queue);

/*
 * queueSize
 * Output : jumlah elemen saat ini
 */
int queueSize(Queue *queue);

#endif