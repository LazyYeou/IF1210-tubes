#include <stdio.h>
#include <string.h>
#include "../header/set.h"
#include "../header/map.h"
#include "../header/tab.h"
#include "../header/matrix.h"
#include "../header/f03_openpage.h"

int main() {
    printf("=== SIMULASI F03 OPEN PAGE UNTUK DI MAIN.C ===\n");

    Set dbUtama; setInit(&dbUtama);
    Map cacheUtama; mapInit(&cacheUtama);
    Matrix graphUtama; matrixInit(&graphUtama);

    // dummy pages custom buat website
    WebPage web0 = {0, "mysteryshack.com", "SELAMAT DATANG DI MYSTERY SHACK!\nTempat paling ajaib di Nangor Falls."};
    WebPage web1 = {1, "itb.ac.id", "Website resmi Institut Teknologi Bandung. In Harmonia Progressio."};
    WebPage web2 = {2, "google.com", "Mesin pencari raksasa."};

    setAdd(&dbUtama, web0);
    setAdd(&dbUtama, web1);
    setAdd(&dbUtama, web2);

    // simulasi relasi antar linked pages yang gunain matrix.h (sementara biarin aja dulu)
    matrixAddEdge(&graphUtama, 0, 1);
    matrixAddEdge(&graphUtama, 1, 0);
    matrixAddEdge(&graphUtama, 1, 2);

    // Testing F03 - Open Page
    openPage(NULL, "mysteryshack.com", &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n");

    openPage(NULL, "itb.ac.id", &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n");

    openPage(NULL, "mysteryshack.com", &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n");

    return 0;
}