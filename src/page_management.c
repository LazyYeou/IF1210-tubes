#include "../header/page_management.h"
#include <stdio.h>
#include <string.h>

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
    for (int i = 0; i < MAX_WEB_PAGES; i++) {
        matrixRemoveEdge(graph, source_id, i);
    }

    char content_copy[MAX_CONTENT_LEN];
    strncpy(content_copy, content, MAX_CONTENT_LEN - 1);
    content_copy[MAX_CONTENT_LEN - 1] = '\0';

    char *token = strtok(content_copy, " \n\t,.");
    while (token != NULL) {
        WebPage *target_page = setFind(db, token);
        if (target_page != NULL && target_page->id != source_id) {
            matrixAddEdge(graph, source_id, target_page->id);
        }
        token = strtok(NULL, " \n\t,.");
    }
}

void add_page(Set *db, Matrix *graph, const char *url) {
    if (setIsFull(db)) {
        printf("Gagal: Kapasitas database utama sudah penuh.\n");
        return;
    }
    if (setContains(db, url)) {
        printf("Gagal: URL '%s' sudah terdaftar dalam sistem.\n", url);
        return;
    }

    WebPage new_page;
    new_page.id = get_next_id(db);
    strncpy(new_page.url, url, MAX_URL_LEN - 1);
    new_page.url[MAX_URL_LEN - 1] = '\0';

    printf("Masukkan Konten Halaman:\n> ");
    fgets(new_page.content, MAX_CONTENT_LEN, stdin);
    new_page.content[strcspn(new_page.content, "\n")] = '\0';

    if (setAdd(db, new_page)) {
        matrixUpdateNodeCount(graph, new_page.id);
        update_graph_edges(db, graph, new_page.id, new_page.content);
        printf("Halaman %s berhasil ditambahkan!\n", url);
    } else {
        printf("Gagal: Terjadi kesalahan saat menyimpan ke database.\n");
    }
}

void edit_page(Set *db, Map *cache, Matrix *graph, const char *url) {
    WebPage *page = setFind(db, url);
    if (page == NULL) {
        printf("Tidak ada halaman dengan url %s!\n", url);
        return;
    }

    if (mapContains(cache, url)) {
        printf("[Status: Cache-Hit] Mengambil data dari cache...\n");
    } else {
        printf("[Status: Cache-Miss] Mengambil data dari database...\n");
    }

    printf("Konten saat ini:\n%s\n", page->content);
    printf("Linked pages:\n");
    int linked_ids[MAX_WEB_PAGES];
    int linked_count = matrixGetLinked(graph, page->id, linked_ids);
    for (int i = 0; i < linked_count; i++) {
        for (int j = 0; j < setSize(db); j++) {
            WebPage *p = setGet(db, j);
            if (p != NULL && p->id == linked_ids[i]) {
                printf("[%d] %s\n", i + 1, p->url);
            }
        }
    }

    char input_content[MAX_CONTENT_LEN];
    printf("Masukkan konten baru (akhiri dengan '.' atau ketik '.' saja jika tidak ingin mengubah konten):\n> ");
    fgets(input_content, MAX_CONTENT_LEN, stdin);
    input_content[strcspn(input_content, "\n")] = '\0';

    if (strcmp(input_content, ".") != 0) {
        size_t len = strlen(input_content);
        if (len > 0 && input_content[len - 1] == '.') {
            input_content[len - 1] = '\0';
        }
        strncpy(page->content, input_content, MAX_CONTENT_LEN - 1);
        page->content[MAX_CONTENT_LEN - 1] = '\0';
        if (mapContains(cache, url)) {
            mapPut(cache, url, input_content);
        }
        update_graph_edges(db, graph, page->id, page->content);
    }

    char input_link[MAX_URL_LEN];
    printf("Masukkan linked pages baru (Ketik 'DONE' jika sudah selesai, atau ketik 'SKIP' jika tidak ingin mengubah linked pages):\n");
    int modified_links = 0;
    while (1) {
        printf("> ");
        fgets(input_link, MAX_URL_LEN, stdin);
        input_link[strcspn(input_link, "\n")] = '\0';

        if (strcmp(input_link, "SKIP") == 0) {
            break;
        }
        if (strcmp(input_link, "DONE") == 0) {
            break;
        }

        if (!modified_links) {
            for (int i = 0; i < MAX_WEB_PAGES; i++) {
                matrixRemoveEdge(graph, page->id, i);
            }
            modified_links = 1;
        }

        WebPage *target_page = setFind(db, input_link);
        if (target_page != NULL && target_page->id != page->id) {
            matrixAddEdge(graph, page->id, target_page->id);
        } else {
            printf("URL tidak valid atau tidak terdaftar.\n");
        }
    }

    printf("Halaman %s berhasil diperbarui!\n", url);
}

void delete_page(Set *db, Map *cache, Matrix *graph, const char *url) {
    WebPage *page = setFind(db, url);
    if (page == NULL) {
        printf("Tidak ada halaman dengan url %s!\n", url);
        return;
    }

    int target_id = page->id;

    if (mapContains(cache, url)) {
        printf("[Status: Cache-Hit] URL ditemukan di cache dan telah dibersihkan.\n");
        mapRemove(cache, url);
    } else {
        printf("[Status: Cache-Miss] URL tidak ditemukan di cache.\n");
    }

    printf("Membersihkan relasi linked pages...\n");
    matrixRemoveNode(graph, target_id);

    if (setRemove(db, url)) {
        printf("Halaman %s berhasil dihapus!\n", url);
    }
}
