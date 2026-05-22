#include "../header/download.h"
#include <stdio.h>
#include <string.h>
#include <math.h>

static int calculate_ticks(const char *url) {
    int len = (int)strlen(url);
    return (int)floor((double)len / 5.0) + 2;
}

static void get_download_filename(const char *url, char *out_filename, int out_size) {
    int len = (int)strlen(url);
    int last_dot = -1;

    for (int i = len - 1; i >= 0; i--) {
        if (url[i] == '.') {
            last_dot = i;
            break;
        }
    }

    if (last_dot > 0) {
        int base_len = last_dot;
        if (base_len >= out_size - 5) {
            base_len = out_size - 5;
        }
        strncpy(out_filename, url, base_len);
        out_filename[base_len] = '\0';
    } else {
        strncpy(out_filename, url, out_size - 5);
        out_filename[out_size - 5] = '\0';
    }

    strcat(out_filename, ".txt");
}

int download_add(Queue *queue, Set *pages, const char *url) {
    WebPage *page = setFind(pages, url);
    if (page == NULL) {
        printf("URL \"%s\" not found in web pages.\n", url);
        return FAILURE;
    }

    if (isQueueFull(queue)) {
        printf("Download queue is full. Cannot add more downloads.\n");
        return FAILURE;
    }

    DownloadItem item;
    strncpy(item.url, url, MAX_URL_LEN - 1);
    item.url[MAX_URL_LEN - 1] = '\0';
    item.total_ticks = calculate_ticks(url);
    item.remaining_ticks = item.total_ticks;

    enqueue(queue, item);

    printf("Downloading \"%s\"... (%d ticks remaining)\n",
           item.url, item.remaining_ticks);
    return SUCCESS;
}

int download_tick(Queue *queue, Set *pages) {
    if (isQueueEmpty(queue)) {
        printf("No downloads in queue.\n");
        return FAILURE;
    }

    int remaining = decrementFrontTick(queue);

    if (remaining > 0) {
        DownloadItem *front = peekFront(queue);
        printf("Downloading \"%s\"... (%d ticks remaining)\n",
               front->url, remaining);
        return SUCCESS;
    }

    DownloadItem completed;
    dequeue(queue, &completed);

    WebPage *page = setFind(pages, completed.url);
    if (page != NULL) {
        download_write_file(completed.url, page->content);
    }

    printf("Download \"%s\" complete!\n", completed.url);
    return SUCCESS;
}

void download_write_file(const char *url, const char *content) {
    char filename[512];
    get_download_filename(url, filename, sizeof(filename));

    FILE *fp = fopen(filename, "w");
    if (fp == NULL) {
        printf("Failed to write file: %s\n", filename);
        return;
    }

    fprintf(fp, "%s", content);
    fclose(fp);

    printf("Saved as \"%s\"\n", filename);
}

void download_display(Queue *queue) {
    if (isQueueEmpty(queue)) {
        printf("Download queue is empty.\n");
        return;
    }

    printf("Download Queue:\n");
    int idx = queue->front;
    for (int i = 0; i < queue->count; i++) {
        DownloadItem *item = &queue->items[idx];
        printf("  %d. \"%s\" - %d/%d ticks remaining\n",
               i + 1, item->url, item->remaining_ticks, item->total_ticks);
        idx = (idx + 1) % DOWNLOAD_MAX_AMOUNT;
    }
}