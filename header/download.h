#ifndef DOWNLOAD_H
#define DOWNLOAD_H

#include "queue.h"
#include "set.h"

int download_add(Queue *queue, Set *pages, const char *url);
int download_tick(Queue *queue, Set *pages);
void download_write_file(const char *url, const char *content);
void download_display(Queue *queue);

#endif