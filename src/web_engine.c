#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#include "../header/web_engine.h"
#include "../header/file_parser.h"
#include "../header/browser_nav.h"
#include "../header/web_graph.h"
#include "../header/download.h"
#include "../header/search.h"
#include "../header/advanced_search.h"
#include "../header/bookmark.h"
#include "../header/page_management.h"
#include "../header/input_validation.h"
#include "../header/save.h"
#include "../header/load.h"

void initBrowserState(BrowserState *state) {
    state->db.data = NULL;
    state->graph.data = NULL;
    state->cache.entries = NULL;
    state->bookmarks.entries = NULL;
    state->tabs.head = NULL;
    state->downloadQueue.items = NULL;
    state->tabCounter = 0;
}

void deinitBrowserState(BrowserState *state) {
    setDeinit(&state->db);
    matrixDeinit(&state->graph);
    mapDeinit(&state->cache);
    mapDeinit(&state->bookmarks);
    tabListDeinit(&state->tabs);
    queueDeinit(&state->downloadQueue);
}

void loadData(BrowserState *state) {
    printf("[SYSTEM] Loading data from configuration files...\n");
    
    if (parseConfig("config/config.txt", state) == FAILURE) {
        printf("[WARNING] Failed to load config/config.txt. Using default capacity.\n");
        setInit(&state->db, MAX_WEB_PAGES);
        matrixInit(&state->graph, MAX_WEB_PAGES);
        mapInit(&state->cache, CACHE_MAX_AMOUNT);
        tabListInit(&state->tabs, TABS_MAX_AMOUNT);
        state->downloadQueue = createQueue(DOWNLOAD_MAX_AMOUNT);

        TabNode *initialNode = (TabNode*) malloc(sizeof(TabNode));
        initialNode->tab = tabCreate("TAB_1", MAX_HISTORY_PER_TAB);
        tabListAppend(&state->tabs, initialNode);
        state->tabCounter = 1;
    } else {
        state->tabCounter = state->tabs.size;
    }

    if (parseWebPages("config/web_pages.csv", &state->db) == FAILURE) {
        printf("[WARNING] Failed to load config/web_pages.csv. Database is empty.\n");
    }

    if (parseLinkedPages("config/linked_pages.csv", &state->graph) == FAILURE) {
        printf("[WARNING] Failed to load config/linked_pages.csv. Graph is empty.\n");
    }
}

void printBanner() {
    printf("\n");
printf("+------------------------------------------------------+\n");
    printf("|                                                      |\n");
    printf("|   _   _   _____   ___  _    _  _____  _____  ______  |\n");
    printf("|  | \\ | | /  ___| / _ \\| |  | |/  ___||  ___| | ___ \\ |\n");
    printf("|  |  \\| | | |  _ / /_\\ \\ |  | |\\ `--. | |__   | |_/ / |\n");
    printf("|  | . ` | | | |_||  _  | |/\\| | `--. \\|  __|  |    /  |\n");
    printf("|  | |\\  | | |__| | | | \\  /\\  //\\__/ /| |___  | |\\ \\  |\n");
    printf("|  \\_| \\_/  \\____/\\_| |_/\\/  \\/ \\____/ \\____/  \\_| \\_| |\n");
    printf("|                                                     |\n");            
    printf("|                 Browser aseli Ngawi                  |\n");            
    printf("|                                                      |\n");
    printf("+------------------------------------------------------+\n");
    printf("   Type 'help' to see the list of available commands.\n\n");
}

void processCommand(BrowserState *state, char *cmd, char *arg) {
    Tab *activeTab = &state->tabs.current->tab;

    // mode in web page opened
    if (activeTab->isOpenPage) {
        if (strcmp(cmd, "home") == 0) {
            activeTab->isOpenPage = 0;
            printf("[SYSTEM] Returning to Main Menu...\n");
            printBanner();
        }
        else if (strcmp(cmd, "back") == 0 || strcmp(cmd, "BACK") == 0) {
            if (arg && !isValidNumber(arg)) {
                printf("[ERROR] '%s' is not a valid number of steps.\n", arg);
                return;
            }
            int steps = (arg) ? atoi(arg) : 1;
            if (steps <= 0) steps = 1;
            int success_count = 0;
            for (int i = 0; i < steps; i++) {
                if (tabBackward(activeTab) == SUCCESS) success_count++;
                else break;
            }
            if (success_count > 0) {
                openPage(activeTab, activeTab->url, &state->cache, &state->db, &state->graph, false);
            }
        }
        else if (strcmp(cmd, "forward") == 0 || strcmp(cmd, "FORWARD") == 0) {
            if (arg && !isValidNumber(arg)) {
                printf("[ERROR] '%s' is not a valid number of steps.\n", arg);
                return;
            }
            int steps = (arg) ? atoi(arg) : 1;
            if (steps <= 0) steps = 1;
            int success_count = 0;
            for (int i = 0; i < steps; i++) {
                if (tabForward(activeTab) == SUCCESS) success_count++;
                else break;
            }
            if (success_count > 0) {
                openPage(activeTab, activeTab->url, &state->cache, &state->db, &state->graph, false);
            }
        }
        else if (strcmp(cmd, "openlinked") == 0) {
            if (!arg) { printf("[ERROR] Usage: openlinked <idx>\n"); return; }
            if (!isValidNumber(arg)) {
                printf("[ERROR] '%s' is not a valid link index.\n", arg);
                return;
            }
            int idx = atoi(arg);
            openLinked(idx, activeTab, &state->cache, &state->db, &state->graph);
        }
        else if (strcmp(cmd, "view_tab_history") == 0) {
            printf("\n--- TAB HISTORY ---\n");
            getTabHistory(activeTab);
        }
        else if (strcmp(cmd, "help") == 0) {
            printf("\n--- BROWSING MODE COMMANDS ---\n");
            printf("home              : Return to Main Menu\n");
            printf("back <n>          : Go back n steps in history\n");
            printf("forward <n>       : Go forward n steps in history\n");
            printf("openlinked <idx>  : Open linked page number <idx>\n");
            printf("view_tab_history  : View history of the current tab\n");
            printf("exit              : Quit the simulator\n");
        }
        else {
            printf("[ERROR] Command '%s' is not available while viewing a page. Type 'home' first.\n", cmd);
        }
    }
    // main menu
    else {
        if (strcmp(cmd, "help") == 0) {
            printf("\n--- MAIN MENU COMMANDS ---\n");
            printf("discover                        : Show 5 random web pages\n");
            printf("search <query>             : Search for web pages in database\n");
            printf("open <url>                 : Open a web URL (F03)\n");
            printf("view_tab_history           : View history of the current tab\n");
            printf("add_page <url>             : Add a new page to database\n");
            printf("edit_page <url>            : Edit page content in database\n");
            printf("delete_page <url>          : Remove a page from database\n");
            printf("download <url>             : Add a URL to download queue\n");
            printf("tick                       : Advance system time (process downloads)\n");
            printf("newtab                     : Create a new tab\n");
            printf("nexttab                    : Switch to the next tab on the right\n");
            printf("prevtab                    : Switch to the previous tab on the left\n");
            printf("checktab                   : Show current tab list status and limits\n");
            printf("add_bookmark <alias> <url> : Add a URL to your bookmarks with an alias\n");
            printf("view_bookmark              : View all bookmarked websites\n");
            printf("delete_bookmark <alias>    : Remove a website from your bookmarks\n");
            printf("open_bookmark <alias>      : Open a bookmarked website using its alias\n");
            printf("save <folder>/             : Save current state to folder\n");
            printf("load <folder>/             : Load new data from folder\n");
            printf("exit                       : Quit the simulator\n");
        }
        else if (strcmp(cmd, "discover") == 0) {
            printf("\nDiscover Random Web Recommendations:\n");
            webPageLCG(&state->db);
        }
        else if (strcmp(cmd, "search") == 0) {
            if (!arg) { printf("[ERROR] Usage: search <query>\n"); return; }
            advanced_search_pages(&state->db, arg);
        }
        else if (strcmp(cmd, "add_bookmark") == 0) {
            if (!arg) { printf("[ERROR] Usage: add_bookmark <alias> <url>\n"); return; }
            char *url_arg = strtok(NULL, " \n");
            if (!url_arg) { printf("[ERROR] Usage: add_bookmark <alias> <url>\n"); return; }
            add_bookmark(&state->bookmarks, arg, url_arg);
        }
        else if (strcmp(cmd, "view_bookmark") == 0) {
            view_bookmark(&state->bookmarks);
        }
        else if (strcmp(cmd, "delete_bookmark") == 0) {
            if (!arg) { printf("[ERROR] Usage: delete_bookmark <alias>\n"); return; }
            delete_bookmark(&state->bookmarks, arg);
        }
        else if (strcmp(cmd, "open_bookmark") == 0) {
            if (!arg) { printf("[ERROR] Usage: open_bookmark <alias>\n"); return; }
            const char *target_url = open_bookmark(&state->bookmarks, arg);
            if (target_url != NULL) {
                while (!isStackEmpty(&activeTab->forwardStack)) {
                    tabForward(activeTab);
                }
                openPage(activeTab, target_url, &state->cache, &state->db, &state->graph, true);
            }
        }
        else if (strcmp(cmd, "open") == 0) {
            if (!arg) { printf("[ERROR] Usage: open <url>\n"); return; }
            if (!isValidUrl(arg)) {
                printf("[ERROR] '%s' is not a valid URL format (e.g., example.com).\n", arg);
                return;
            }
            
            while (!isStackEmpty(&activeTab->forwardStack)) {
                tabForward(activeTab);
            }

            openPage(activeTab, arg, &state->cache, &state->db, &state->graph, true);
        }
        else if (strcmp(cmd, "view_tab_history") == 0) {
            printf("\n--- TAB HISTORY ---\n");
            getTabHistory(activeTab);
        }
        else if (strcmp(cmd, "download") == 0) {
            if (!arg) { printf("[ERROR] Usage: download <url>\n"); return; }
            if (!isValidUrl(arg)) {
                printf("[ERROR] '%s' is not a valid URL format.\n", arg);
                return;
            }
            download_add(&state->downloadQueue, &state->db, arg);
        }
        else if (strcmp(cmd, "tick") == 0) {
            download_tick(&state->downloadQueue, &state->db);
        }
        else if (strcmp(cmd, "add_page") == 0) {
            if (!arg) { printf("[ERROR] Usage: add_page <url>\n"); return; }
            if (!isValidUrl(arg)) {
                printf("[ERROR] '%s' is not a valid URL format.\n", arg);
                return;
            }
            add_page(&state->db, &state->graph, arg);
        }
        else if (strcmp(cmd, "edit_page") == 0) {
            if (!arg) { printf("[ERROR] Usage: edit_page <url>\n"); return; }
            if (!isValidUrl(arg)) {
                printf("[ERROR] '%s' is not a valid URL format.\n", arg);
                return;
            }
            edit_page(&state->db, &state->cache, &state->graph, arg);
        }
        else if (strcmp(cmd, "delete_page") == 0) {
            if (!arg) { printf("[ERROR] Usage: delete_page <url>\n"); return; }
            if (!isValidUrl(arg)) {
                printf("[ERROR] '%s' is not a valid URL format.\n", arg);
                return;
            }
            delete_page(&state->db, &state->cache, &state->graph, &state->tabs, arg);
        }
        else if (strcmp(cmd, "newtab") == 0) {
            if (state->tabs.size >= state->tabs.capacity) {
                printf("[ERROR] Failed! Active tabs limit reached (%d)\n", state->tabs.capacity);
            } else {
                state->tabCounter++;
                char newTabName[16];
                snprintf(newTabName, sizeof(newTabName), "TAB%d", state->tabCounter);
                TabNode *newNode = (TabNode*) malloc(sizeof(TabNode));
                newNode->tab = tabCreate(newTabName, MAX_HISTORY_PER_TAB);
                if (tabListAppend(&state->tabs, newNode) == SUCCESS) {
                    printf("[SUCCESS] Tab '%s' created.\n", newTabName);
                    while (state->tabs.current->next != NULL) tabListNext(&state->tabs, 1);
                } else free(newNode);
            }
        }
        else if (strcmp(cmd, "nexttab") == 0) {
            if (tabListNext(&state->tabs, 1) == SUCCESS) printf("[SYSTEM] Switched to the next tab.\n");
            else printf("[WARNING] No more tabs to the right.\n");
        }
        else if (strcmp(cmd, "prevtab") == 0) {
            if (tabListPrev(&state->tabs, 1) == SUCCESS) printf("[SYSTEM] Switched to the previous tab.\n");
            else printf("[WARNING] No more tabs to the left.\n");
        }
        else if (strcmp(cmd, "checktab") == 0) {
            printf("\n--- TAB LIST STATUS ---\n");
            printf(" Active Tabs      : %d / %d\n", state->tabs.size, state->tabs.capacity);
            printf(" Current Position : %s\n", activeTab->name);
        }
        else if (strcmp(cmd, "save") == 0) {
            if (!arg) { printf("[ERROR] Usage: save <folder>/\n"); return; }
            printf("Saving data into %s folder...\n", arg);
            if (folderExists(arg)) {
                printf("WARNING: %s folder found, overwrite? (y/n) ", arg);
                char confirm[10];
                if (fgets(confirm, sizeof(confirm), stdin)) {
                    if (confirm[0] != 'y' && confirm[0] != 'Y') {
                        printf("[SYSTEM] Save cancelled.\n");
                        return;
                    }
                    printf("Overwriting %s folder...\n", arg);
                }
            } else {
                if (!createFolder(arg)) {
                    printf("[ERROR] Failed to create folder %s\n", arg);
                    return;
                }
            }
            if (saveState(arg, state)) printf("Data saved!\n");
            else printf("[ERROR] System failure during save.\n");
        }
        else if (strcmp(cmd, "load") == 0) {
            if (!arg) { printf("[ERROR] Usage: load <folder>/\n"); return; }
            printf("Loading new data from %s folder...\n", arg);
            if (loadFromFolder(arg, state) == SUCCESS) {
                printf("New data loaded\n");
            } else {
                printf("Error: %s folder not found!\n", arg);
            }
        }
        else {
            printf("[ERROR] Command '%s' not recognized in Main Menu. Type 'help'.\n", cmd);
        }
    }
}

void runSimulator(BrowserState *state) {
    char input[512];
    while (true) {
        Tab *activeTab = &state->tabs.current->tab;
        
        printf("\n _________________________________________________________________\n");
        if (activeTab->isOpenPage) {
            printf(" [ VIEWING: %-15s | CMD: home, back, forward, openlinked ]\n", activeTab->url);
        } else {
            printf(" [ MAIN MENU | TAB: %-10s | URL: %-25s ]\n", 
                   activeTab->name, 
                   strlen(activeTab->url) > 0 ? activeTab->url : "(Empty)");
        }
        printf(" -----------------------------------------------------------------\n");
        printf(" %s > ", activeTab->isOpenPage ? "page" : "browser");

        if (!fgets(input, sizeof(input), stdin)) break;

        char *cmd = strtok(input, " \n");
        if (!cmd) continue;

        char *arg = strtok(NULL, " \n");

        if (strcmp(cmd, "exit") == 0) {
            char choice[10];
            printf("\nSave data before exit? (y/n)\n\n>>> ");
            if (fgets(choice, sizeof(choice), stdin)) {
                if (choice[0] == 'y' || choice[0] == 'Y') {
                    char folder[MAX_PATH_LEN];
                    printf("\nPlease input the save folder\n\n>>> ");
                    if (fgets(folder, sizeof(folder), stdin)) {
                        folder[strcspn(folder, "\n")] = 0;
                        printf("\nSaving data into %s folder...\n", folder);
                        if (saveState(folder, state) == SUCCESS) {
                            printf("Data saved!\n");
                        } else {
                            printf("Failed to save data.\n");
                        }
                    }
                }
            }
            printf("Sayonara...\n");
            break;
        } 
        
        processCommand(state, cmd, arg);
    }
}
