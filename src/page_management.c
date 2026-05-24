#include "../header/page_management.h"
#include "../header/input_validation.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

static int get_next_id(Set *db) {
    int max_id = -1;
    for (int i = 0; i < setSize(db); i++) {
        WebPage *p = setGet(db, i);
        if (p != NULL && p->id > max_id) {
            max_id = p->id;
        }
    }
    return max_id + 1;
}

static void update_graph_edges(Set *db, Matrix *graph, int source_id, const char *content) {
    for (int i = 0; i < graph->capacity; i++) {
        matrixRemoveEdge(graph, source_id, i);
    }

    char content_copy[MAX_CONTENT_LEN];
    strncpy(content_copy, content, MAX_CONTENT_LEN - 1);
    content_copy[MAX_CONTENT_LEN - 1] = '\0';

    char *token = strtok(content_copy, " \n\t,.");
    while (token != NULL) {
        // Hanya tambahkan link jika token adalah URL yang valid secara format
        if (isValidUrl(token)) {
            WebPage *target_page = setFind(db, token);
            if (target_page != NULL && target_page->id != source_id) {
                matrixAddEdge(graph, source_id, target_page->id);
            }
        }
        token = strtok(NULL, " \n\t,.");
    }
}

void add_page(Set *db, Matrix *graph, const char *url) {
    if (setIsFull(db)) {
        printf("[ERROR] Database capacity reached.\n");
        return;
    }
    if (setContains(db, url)) {
        printf("[ERROR] URL '%s' already exists.\n", url);
        return;
    }

    WebPage new_page;
    new_page.id = get_next_id(db);
    strncpy(new_page.url, url, MAX_URL_LEN - 1);
    new_page.url[MAX_URL_LEN - 1] = '\0';

    printf("Enter Page Content:\n> ");
    if (fgets(new_page.content, MAX_CONTENT_LEN, stdin)) {
        new_page.content[strcspn(new_page.content, "\n")] = '\0';
    }

    if (setAdd(db, new_page)) {
        matrixUpdateNodeCount(graph, new_page.id);
        update_graph_edges(db, graph, new_page.id, new_page.content);
        printf("[SUCCESS] Page %s added.\n", url);
    } else {
        printf("[ERROR] System failure while adding page.\n");
    }
}

void edit_page(Set *db, Map *cache, Matrix *graph, const char *url) {
    WebPage *page = setFind(db, url);
    if (page == NULL) {
        printf("[ERROR] Page %s not found.\n", url);
        return;
    }

    if (mapContains(cache, url)) {
        printf("[Status: Cache-Hit] Retrieving from cache...\n");
    } else {
        printf("[Status: Cache-Miss] Retrieving from database...\n");
    }

    printf("Current Content:\n%s\n", page->content);
    printf("Linked pages:\n");
    int *linked_ids = (int*) malloc(graph->capacity * sizeof(int));
    if (linked_ids) {
        int linked_count = matrixGetLinked(graph, page->id, linked_ids);
        for (int i = 0; i < linked_count; i++) {
            WebPage *p = setFindById(db, linked_ids[i]);
            if (p != NULL) {
                printf("[%d] %s\n", i + 1, p->url);
            }
        }
        free(linked_ids);
    }

    char input_content[MAX_CONTENT_LEN];
    printf("Enter new content (End with '.' or just '.' to skip):\n> ");
    if (fgets(input_content, MAX_CONTENT_LEN, stdin)) {
        input_content[strcspn(input_content, "\n")] = '\0';

        if (strcmp(input_content, ".") != 0) {
            size_t old_len = strlen(page->content);
            size_t input_len = strlen(input_content);
            if (input_len > 0 && input_content[input_len-1] == '.') input_content[input_len-1] = '\0';

            if (old_len > 0) strncat(page->content, "\n", MAX_CONTENT_LEN - old_len - 1);
            strncat(page->content, input_content, MAX_CONTENT_LEN - strlen(page->content) - 1);
            
            if (mapContains(cache, url)) mapPut(cache, url, page->content);
            update_graph_edges(db, graph, page->id, page->content);
        }
    }

    char input_link[MAX_URL_LEN];
    printf("Enter new linked pages to ADD (Type 'DONE' or 'SKIP' to finish):\n");
    while (1) {
        printf("> ");
        if (!fgets(input_link, MAX_URL_LEN, stdin)) break;
        input_link[strcspn(input_link, "\n")] = '\0';

        if (strcmp(input_link, "SKIP") == 0 || strcmp(input_link, "DONE") == 0) break;

        if (!isValidUrl(input_link)) {
            printf("[ERROR] Invalid URL format.\n");
            continue;
        }

        WebPage *target_page = setFind(db, input_link);
        if (target_page != NULL && target_page->id != page->id) {
            matrixAddEdge(graph, page->id, target_page->id);
        } else {
            printf("[ERROR] URL not registered or self-link.\n");
        }
    }

    printf("[SUCCESS] Page %s updated.\n", url);
}

void delete_page(Set *db, Map *cache, Matrix *graph, TabList *tabs, const char *url) {
    WebPage *page = setFind(db, url);
    if (page == NULL) {
        printf("[ERROR] Page %s not found.\n", url);
        return;
    }

    int target_id = page->id;

    if (mapContains(cache, url)) {
        printf("[SYSTEM] Cleaning cache entry...\n");
        mapRemove(cache, url);
    }

    printf("[SYSTEM] Cleaning browsing history in all tabs...\n");
    TabNode *current_node = tabs->head;
    while (current_node != NULL) {
        Tab *t = &current_node->tab;
        stackPurge(&t->backStack, url);
        stackPurgeEmpty(&t->backStack);
        stackPurge(&t->forwardStack, url);
        stackPurgeEmpty(&t->forwardStack);
        
        if (strcmp(t->url, url) == 0) {
            t->url[0] = '\0';
            t->isOpenPage = 0;
            if (!isStackEmpty(&t->backStack)) {
                popStack(&t->backStack, t->url);
                t->isOpenPage = 1;
            }
        }
        current_node = current_node->next;
    }

    printf("[SYSTEM] Removing graph relations...\n");
    matrixRemoveNode(graph, target_id);

    if (setRemove(db, url)) {
        printf("[SUCCESS] Page %s deleted from system.\n", url);
    }
}
