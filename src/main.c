#include "../header/web_engine.h"

int main() {
    BrowserState state;
    initBrowserState(&state);
    loadData(&state);
    printBanner();
    runSimulator(&state);
    deinitBrowserState(&state);

    return 0;
}
