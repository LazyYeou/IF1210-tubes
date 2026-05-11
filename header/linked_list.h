#ifndef LINKED_LIST_H
#define LINKED_LIST_H

#include "types.h"
#include "tab.h"

/**
 * @brief Membentuk struct PageNode untuk menyimpan informasi tab
 */
typedef struct TabNode {
    Tab tab;
    struct TabNode *next;
} TabNode;

/**
 * @brief LinkedList untuk menyimpan daftar tab aktif
 */
typedef struct {
    TabNode *head;
    TabNode *tail;
    int size;
} TabList;

/**
 * @brief Inisialisasi TabList kosong
 * 
 * @param list pointer ke TabList 
 * @return TabList 
 */
TabList initTabList();

/**
 * @brief Cek apakah TabList kosong
 * 
 * @param list pointer ke TabList 
 * @return 1 jika kosong, 0 jika tidak 
 */
int isEmptyTabList(TabList *list);

/**
 * @brief Cek apakah TabList sudah penuh
 * 
 * @param list pointer ke TabList 
 * @return 1 jika penuh, 0 jika tidak  
 */
int isTabListFull(TabList *list);

/**
 * @brief Mengambil jumlah tab sedang aktif
 * 
 * @param list pointer ke TabList 
 * @return jumlah tab aktif 
 */
int getSizeTabList(TabList *list);

/**
 * @brief Menambahkan tab baru di akhir TabList
 * 
 * @param list pointer ke TabList
 * @param tab tab yang akan ditambahkan
 * @return 1 jika berhasil, 0 jika gagal (ex: TabList penuh) 
 */
int insertTabList(TabList *list, Tab tab);

/**
 * @brief Menghapus tab pada index tertentu di TabList
 * 
 * @param list pointer ke TabList
 * @param index index tab yang akan dihapus
 * @return 1 jika berhasil, 0 jika gagal (ex: index melebihi size)
 */
int deleteTabList(TabList *list, int index);

/**
 * @brief Mengambil pointer ke TabNode pada index tertentu di TabList 
 * 
 * @param list pointer ke TabList
 * @param index index tab yang akan diambil
 * @return pointer ke TabNode jika berhasil, NULL jika gagal (ex: index melebihi size)
 */
 TabNode *getTabNode(TabList *list, int index);

 /**
 * @brief Mengambil pointer ke Tab pada index tertentu di TabList
 * 
 * @param list pointer ke TabList
 * @param index index tab yang akan diambil
 * @return pointer ke Tab jika berhasil, NULL jika gagal (ex: index melebihi size)
 */
 Tab *getTab(TabList *list, int index);

 /**
 * @brief Menhitung indeks relatif setelah navigasi tab
 * 
 * @param list pointer ke TabList
 * @param currentIndex index tab saat ini
 * @param offset offset relatif dari currentIndex (positif untuk ke kanan / next, negatif untuk ke kiri / previous)
 * @return indeks relatif setelah navigasi, atau -1 jika offset melebihi batas TabList
 */
 int getRelativeIndex(TabList *list, int currentIndex, int offset);

 /**
  * @brief Menampilkan daftar tab aktif 
  * 
  * @param list pointer ke TabList
  */
 void displayTabList(TabList *list);

 /**
  * @brief Mengosongkan seluruh TabList dan membebaskan alokasi memori yang digunakan
  * 
  * @param list pointer ke TabList
  */
 void freeTabList(TabList *list);

#endif