#ifndef SET_H
#define SET_H

#include "linked_list.h"

/*
 * Struct: Set
 * Kumpulan Page yang unik (tidak ada URL duplikat)
 * Diimplementasikan menggunakan LinkedList
 */
typedef struct {
    LinkedList pages;
    int        size;
} Set;

/* --- Operasi Set --- */

/*
 * createSet
 * Output : Set kosong
 */
Set createSet();

/*
 * insertPage
 * Input  : set*, page yang akan ditambahkan
 * Output : SUCCESS jika berhasil,
 *          FAILURE jika URL sudah ada (duplikat)
 */
int insertPage(Set *set, Page page);

/*
 * deletePage
 * Input  : set*, url halaman yang dihapus
 * Output : SUCCESS / NOT_FOUND
 */
int deletePage(Set *set, const char *url);

/*
 * findPage  — linear search, dipakai F03
 * Input  : set*, url target
 * Output : pointer ke Page, NULL jika tidak ditemukan
 */
Page *findPage(Set *set, const char *url);

/*
 * findPageById
 * Input  : set*, id target
 * Output : pointer ke Page, NULL jika tidak ditemukan
 */
Page *findPageById(Set *set, int id);

/*
 * isInSet
 * Input  : set*, url
 * Output : 1 jika ada, 0 jika tidak
 */
int isInSet(Set *set, const char *url);

/*
 * updatePage
 * Input  : set*, url target, content baru
 * Output : SUCCESS / NOT_FOUND
 * Efek   : mengganti konten halaman yang URL-nya cocok
 */
int updatePage(Set *set, const char *url, const char *newContent);

/*
 * getSetSize
 * Output : jumlah Page dalam Set
 */
int getSetSize(Set *set);

/*
 * getPageAtIndex
 * Input  : set*, index (0-based)
 * Output : pointer ke Page, NULL jika out of range
 * Kegunaan: untuk iterasi saat Discover (LCG random access)
 */
Page *getPageAtIndex(Set *set, int index);

/*
 * getNextId
 * Output : id terbesar di Set + 1 (untuk auto-increment)
 */
int getNextId(Set *set);

/*
 * destroySet
 * Efek   : membebaskan semua memori Set
 */
void destroySet(Set *set);

#endif