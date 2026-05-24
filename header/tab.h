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
 * Input  : nama tab (misal "TAB1"), stack capacity
 * Output : Tab baru dengan kedua stack dialokasikan
 */
Tab tabCreate(const char *name, int stackCapacity);

/*
 * tabDeinit
 * Input  : tab*
 * Efek   : membebaskan stack di dalam tab
 */
void tabDeinit(Tab *tab);

/*
 * tabOpenPage
 * Input  : tab*, url yang dibuka
 * Efek   : push currentUrl ke backStack (jika ada),
 *          kosongkan forwardStack,
 *          set currentUrl = url baru
 */
void tabOpenPage(Tab *tab, const char *url);

/*
 * tabBackward
 * Input  : tab*, buffer output untuk URL tujuan
 * Output : SUCCESS / FAILURE (jika backStack kosong)
 * Efek   : push currentUrl ke forwardStack,
 *          pop dari backStack → currentUrl baru
 */
int tabBackward(Tab *tab);

/*
 * tabForward
 * Input  : tab*, buffer output untuk URL tujuan
 * Output : SUCCESS / FAILURE (jika forwardStack kosong)
 * Efek   : push currentUrl ke backStack,
 *          pop dari forwardStack → currentUrl baru
 */
int tabForward(Tab *tab);

/*
 * tabGetHistorySize
 * Output : total panjang riwayat
 *          (backStack.size + 1 jika ada currentUrl + forwardStack.size)
 */
int tabGetHistorySize(Tab *tab);

void getTabHistory(Tab *tab);
#endif