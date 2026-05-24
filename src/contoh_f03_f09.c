#include <stdio.h>
#include <string.h>
#include "../header/set.h"
#include "../header/map.h"
#include "../header/tab.h"
#include "../header/matrix.h"
#include "../header/f03_openpage.h"
#include "../header/f09_webgraph.h"

int main() {
    printf("=== SIMULASI F03 OPEN PAGE & F09 WEB GRAPH UNTUK DI MAIN.C ===\n");

    Set dbUtama; setInit(&dbUtama);
    Map cacheUtama; mapInit(&cacheUtama);
    Matrix graphUtama; matrixInit(&graphUtama);

    // buat tab manual, kalo misal fungsinya belum ada
    Tab tabAktif;
    strcpy(tabAktif.name, "TAB1");
    tabAktif.currentUrl[0] = '\0';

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

    // testing open page dan open linked
    printf(">>> test: user belum buka tab apapun, ibarat masih diem di homepage browser\n");
    printf(">>> openlinked 1\n");
    openLinked(1, &tabAktif, &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n\n");

    printf(">>> test 2: user buka page biasa (f03) \n");
    strcpy(tabAktif.currentUrl, "mysteryshack.com");
    openPage(&tabAktif, "mysteryshack.com", &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n\n");

    printf(">>> test 3: user klik link yang pertama di mysteryshack.com\n");
    printf(">>> openlinked 1\n");
    openLinked(1, &tabAktif, &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n\n");

    printf(">>> test 4: user lagi di itb.ac.id, coba klik link urutan 3 padahal cuman ada 2 linked pages\n");
    printf(">>> openlinked 3\n");
    strcpy(tabAktif.currentUrl, "itb.ac.id");
    openLinked(3, &tabAktif, &cacheUtama, &dbUtama, &graphUtama);
    printf("--------------------------------------------------\n\n");

    return 0;
}