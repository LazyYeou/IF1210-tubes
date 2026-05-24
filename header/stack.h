#ifndef STACK_H
#define STACK_H

#include "config.h"
#include "types.h"

/**
 * @brief Membentuk struct Stack untuk menyimpan riwayat navigasi (back/forward) dalam satu tab
 * 
 */
typedef struct {
    WebPage *pages;
    int  top;  
    int  capacity;
} Stack;

/**
 * @brief Inisialisasi Stack dengan alokasi dinamis.
 * 
 * @param stack pointer ke Stack
 * @param capacity kapasitas maksimal stack
 */
void initStack(Stack *stack, int capacity);

/**
 * @brief Membebaskan memori Stack.
 * 
 * @param stack pointer ke Stack
 */
void deinitStack(Stack *stack);

/**
 * @brief Cek apakah stack kosong 
 * 
 * @param stack pointer ke Stack yang akan dicek
 * @return int 1 jika kosong, 0 jika tidak 
 */
int isStackEmpty(Stack *stack);

/**
 * @brief Cek apakah stack penuh 
 * 
 * @param stack pointer ke Stack yang akan dicek
 * @return int 1 jika penuh, 0 jika tidak 
 */
int isStackFull(Stack *stack);

/**
 * @brief Menghitung jumlah elemen dalam stack
 * 
 * @param stack pointer ke Stack yang akan dihitung
 * @return int jumlah elemen dalam stack
 */
int stackSize(Stack *stack);

/**
 * @brief Menambahkan URL baru ke stack, jika tidak penuh
 * 
 * @param stack pointer ke Stack yang akan dikosongkan
 * @param url URL yang akan ditambahkan ke stack
 * @return 1 jika berhasil, 0 jika stack penuh
 */
int pushStack(Stack *stack, const char *url);

/**
 * @brief Menghapus URL paling atas dari stack, jika tidak kosong
 * 
 * @param stack pointer ke Stack yang akan dikosongkan
 * @return int 1 jika berhasil, 0 jika stack kosong
 */
int popStack(Stack *stack, char *url);

/**
 * @brief Mengambil address URL paling atas dari stack tanpa mengubah stack
 * 
 * @param stack pointer ke Stack yang akan dicek
 * @return const char* pointer ke URL paling atas, NULL jika stack kosong
 */
const char *peekStack(Stack *stack);

/**
 * @brief Mengosongkan stack, set top = -1 dan size = 0
 * 
 * @param stack pointer ke Stack yang akan dikosongkan
 */
void clearStack(Stack *stack);

/**
 * @brief Menghapus semua kemunculan suatu URL dari stack.
 * 
 * @param s 
 * @param url 
 */
void stackPurge(Stack *s, const char *url);

/**
 * @brief Menghapus semua entry yang memiliki URL kosong (shifting).
 * 
 * @param s 
 */
void stackPurgeEmpty(Stack *s);


#endif