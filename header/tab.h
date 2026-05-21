#ifndef TAB_H
#define TAB_H

#include "../header/stack.h"
#include "config.h"

/*
 * Struct: Tab
 */
typedef struct {
    char name[MAX_TAB_NAME_LEN];
    Stack backStack;
    Stack forwardStack;
    char url[MAX_URL_LEN];
    int isOpenPage;
} Tab;


/* --- Operasi Tab --- */

/*
 * createTab
 * Input  : nama tab (misal "TAB1")
 * Output : Tab baru dengan kedua stack kosong
 */
Tab tabCreate(const char *name);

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