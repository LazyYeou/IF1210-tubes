#include <stdio.h>
#include "../header/web_engine.h"
#include "../header/load.h"

int main(int argc, char *argv[]) {
    BrowserState state;
    char *initial_folder = (argc > 1) ? argv[1] : "config/";

    initBrowserState(&state);
    if (loadFromFolder(initial_folder, &state) == FAILURE) {
        printf("[SYSTEM] Initial load from %s failed..\n", initial_folder);
    }
    
    printBanner();
    runSimulator(&state);
    deinitBrowserState(&state);

    return 0;
}
