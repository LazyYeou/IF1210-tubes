#include <stdio.h>
#include <string.h>
#include "../header/f09_webgraph.h"

void openLinked(int indeksLinked, Tab *currentTab, Map *cache, Set *db, Matrix *graph) {
    // validasi: memastikan kalo ada halaman yang lagi dibuka di tab sekarang
    if (strlen(currentTab->currentUrl) == 0) {
        printf("ERROR: COMMAND HANYA DAPAT DIGUNAKAN SAAT HALAMAN WEB TERBUKA!\n");
        return;
    }

    // pencarian id halaman yang lagi dibuka dari set
    WebPage *currentPage = setFind(db, currentTab->currentUrl);
    if (currentPage == NULL) {
        printf("ERROR: Data halaman tidak ditemukan\n");
    }

    int currentPageId = currentPage->id;

    // pencarian url target
    int nomorUrut = 1;
    int i;
    int maxPages = setSize(db);
    char urlTarget[100] = "";

    for(i = 0; i < maxPages; i++) {
        if (matrixHasEdge(graph, currentPageId, i)) {
            if (nomorUrut == indeksLinked) {
                WebPage *linkedPage = setGet(db, i);
                if (linkedPage != NULL) {
                    strcpy(urlTarget, linkedPage->url);
                }
                break;
            }
            nomorUrut++;
        }
    }

    // membuka linked page dari page utama
    if (strlen(urlTarget) > 0) {
        openPage(currentTab, urlTarget, cache, db, graph);
    } else {
        printf("ERROR: Halaman tidak memiliki tautan yang bisa dibuka pada indeks %d\n", indeksLinked);
    }
}