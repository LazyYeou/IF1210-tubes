#ifndef SET_H
#define SET_H

#include "types.h"
#include "config.h"

typedef struct {
    WebPage *data;
    int size;
    int capacity;
} Set;

/**
 * @brief Inisialisasi set dengan alokasi dinamis.
 * 
 * @param s 
 * @param capacity
 */
void setInit(Set *s, int capacity);

/**
 * @brief Membebaskan memori yang digunakan oleh set.
 * 
 * @param s 
 */
void setDeinit(Set *s);

/**
 * @brief Menambah WebPage ke dalam set.
 * 
 * @param s 
 * @param page 
 * @return 1 jika berhasil, 0 jika set sudah penuh atau URL sudah ada.
 */
int setAdd(Set *s, WebPage page);

/**
 * @brief Mencari WebPage dalam set berdasarkan URL.
 * 
 * @param s 
 * @param id 
 * @return pointer ke WebPage jika ditemukan, NULL jika tidak ditemukan.
 */
WebPage* setFind(Set *s, const char *url);

/**
 * @brief Mencari WebPage dalam set berdasarkan ID.
 * 
 * @param s 
 * @param id 
 * @return pointer ke WebPage jika ditemukan, NULL jika tidak ditemukan.
 */
WebPage* setFindById(Set *s, int id);

/**
 * @brief Menghapus WebPage dari set berdasarkan URL.
 * 
 * @param s 
 * @param url 
 * @return 1 jika berhasil, 0 jika URL tidak ditemukan.
 */
int setRemove(Set *s, const char *url);
 
/**
 * @brief Mengecek apakah URL ada dalam set.
 * 
 * @param s 
 * @param url 
 * @return 1 jika ada, 0 jika tidak.
 */
int setContains(Set *s, const char *url);
 
/**
 * @brief Mendapatkan WebPage berdasarkan indeks dalam set.
 * 
 * @param s 
 * @param index 
 * @return pointer ke WebPage jika index valid, NULL jika index di luar batas.
 */
WebPage *setGet(Set *s, int index);

/**
 * @brief Mengembalikan jumlah WebPage yang saat ini disimpan dalam set.
 * 
 * @param s 
 * @return jumlah WebPage dalam set.
 */
int setSize(Set *s);

/**
 * @brief Mengecek apakah set sudah penuh.
 * 
 * @param s 
 * @return 1 jika penuh, 0 jika masih ada ruang.
 */
int setIsFull(Set *s);
 
/**
 * @brief Mengecek apakah set kosong.
 * 
 * @param s 
 * @return 1 jika kosong, 0 jika ada WebPage di dalamnya.
 */
int setIsEmpty(Set *s);

int LCG();
int getLCGRange(int range);
void webPageLCG(Set *S);
 
#endif