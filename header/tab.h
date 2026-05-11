#ifndef TAB_H
#define TAB_H

#include "stack.h"

/*
 * Struct: Tab
 * Satu tab browser dengan riwayat navigasi sendiri
 */
typedef struct {
    char  name[MAX_TAB_NAME_LEN];   /* "TAB1", "TAB2", dst */
    Stack backStack;                /* riwayat halaman sebelumnya */
    Stack forwardStack;             /* riwayat forward setelah back */
    char  currentUrl[MAX_URL_LEN];  /* URL yang sedang dibuka, "" jika belum ada */
    int   hasPage;                  /* 1 jika sedang membuka halaman */
} Tab;

/* --- Operasi Tab --- */

/*
 * createTab
 * Input  : nama tab (misal "TAB1")
 * Output : Tab baru dengan kedua stack kosong
 */
Tab createTab(const char *name);

/*
 * tabOpenPage
 * Input  : tab*, url yang dibuka
 * Efek   : push currentUrl ke backStack (jika ada),
 *          kosongkan forwardStack,
 *          set currentUrl = url baru
 */
void tabOpenPage(Tab *tab, const char *url);

/*
 * tabGoBack
 * Input  : tab*, buffer output untuk URL tujuan
 * Output : SUCCESS / FAILURE (jika backStack kosong)
 * Efek   : push currentUrl ke forwardStack,
 *          pop dari backStack → currentUrl baru
 */
int tabGoBack(Tab *tab, char *outUrl);

/*
 * tabGoForward
 * Input  : tab*, buffer output untuk URL tujuan
 * Output : SUCCESS / FAILURE (jika forwardStack kosong)
 * Efek   : push currentUrl ke backStack,
 *          pop dari forwardStack → currentUrl baru
 */
int tabGoForward(Tab *tab, char *outUrl);

/*
 * tabCanGoBack
 * Output : 1 jika backStack tidak kosong
 */
int tabCanGoBack(Tab *tab);

/*
 * tabCanGoForward
 * Output : 1 jika forwardStack tidak kosong
 */
int tabCanGoForward(Tab *tab);

/*
 * tabGetHistorySize
 * Output : total panjang riwayat
 *          (backStack.size + 1 jika ada currentUrl + forwardStack.size)
 */
int tabGetHistorySize(Tab *tab);

#endif