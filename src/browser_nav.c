#include <stdio.h>
#include <stdbool.h>
#include "../header/browser_nav.h"
#include "../header/matrix.h"

void openPage(Tab *currentTab, const char *urlTarget, Map *cache, Set *db, Matrix *graph, bool addToHistory) {
    int isFound = 0;
    int currentPageId = -1;

    printf("\n>>> open %s\n", urlTarget);

    // Pengecekan di cache
    if (mapContains(cache, urlTarget)) {
        printf("[Status: Cache-Hit] getting data from cache...\n\n");
        char *content = mapGet(cache, urlTarget);
        printf("%s\n\n", content);
        isFound = 1;

        WebPage *page = setFind(db, urlTarget);
        if (page != NULL) {
            currentPageId = page->id;
        }
    }

    else if (setContains(db, urlTarget)) {
        printf("[Status: Cache-Miss] getting data from database...\n\n");
        WebPage *page = setFind(db, urlTarget);
        if (page != NULL) {
            printf("%s\n\n", page->content);
            currentPageId = page->id;
            isFound = 1;
            mapPut(cache, urlTarget, page->content);
        }
    }
    else {
        printf("404 Not Found! Page not found\n");
        return;
    }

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
            printf("No linked pages.\n");
        }
    }
}
