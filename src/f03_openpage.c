#include <stdio.h>
#include <stdbool.h>
#include "../header/f03_openpage.h"
#include "../header/matrix.h"

void openPage(Tab *currentTab, const char *urlTarget, Map *cache, Set *db, Matrix *graph, bool addToHistory) {
    int isFound = 0;
    int currentPageId = -1;

    // sementara dipake karena belum ada kode di main.c nya
    printf("\n>>> open %s\n", urlTarget);

    // Pengecekan di cache
    if (mapContains(cache, urlTarget)) {
        printf("[Status: Cache-Hit] Mengambil data dari cache...\n\n");
        char *content = mapGet(cache, urlTarget);
        printf("%s\n\n", content);
        isFound = 1;

        WebPage *page = setFind(db, urlTarget);
        if (page != NULL) {
            currentPageId = page->id;
        }
    }
    // pengecekan di set ketika di cache ga ada
    else if (setContains(db, urlTarget)) {
        printf("[Status: Cache-Miss] Mengambil data dari database...\n\n");
        WebPage *page = setFind(db, urlTarget);
        if (page != NULL) {
            printf("%s\n\n", page->content);
            currentPageId = page->id;
            isFound = 1;
            mapPut(cache, urlTarget, page->content);
        }
    }
    // ketika tidak ada di cache ataupun set, maka not found
    else {
        printf("404 Not Found! Halaman tak ditemukan\n");
        return;
    }

    // Bagian yang mencetak linked pages
    if (isFound && currentPageId != -1) {
        if (addToHistory) {
            tabOpenPage(currentTab, urlTarget);
        }
        
        printf("Linked Pages:\n");
        int nomorUrut = 1;

        for (int i = 0; i < graph->capacity; i++) {
            if (matrixHasEdge(graph, currentPageId, i)) {
                WebPage *linkedPage = setFindById(db, i);
                if (linkedPage != NULL) {
                    printf("[%d] %s\n", nomorUrut, linkedPage->url);
                    nomorUrut++;
                }
            }
        }

        if (nomorUrut == 1) {
            printf("Tidak ada tautan ke halaman lain. \n");
        }
    }
}
