#ifndef LIST_H
#define LIST_H

typedef int ElType;

#define IDX_UNDEF  -1   /* nanti disesuain lagi dengan config.h yang bakal dibikin setelah plan developemntnya sudah mateng, sementara value aja langsung */

#define LIST_CAPACITY  100  /* Nanti akan ditetapin lagi setelah plan baru*/

typedef struct {
    ElType contents[LIST_CAPACITY];
    int nEff;
} List;

/* ===== KONSTRUKTOR ===== */
void CreateList(List *l);

/* ===== SELEKTOR ===== */
/*
 * isEmpty
 * Prekondisi : l terdefinisi
 * Return     : 1 jika nEff == 0, 0 jika tidak
 */
int isEmpty(List l);

/*
 * isFull
 * Return : 1 jika nEff == LIST_CAPACITY
 */
int isFull(List l);

/*
 * length
 * Return : l.nEff (jumlah elemen efektif)
 */
int length(List l);

/*
 * getElmt
 * Prekondisi : l tidak kosong, 0 <= i <= nEff-1
 * Return     : elemen list pada indeks lojik i
 */
ElType getElmt(List l, int i);

/*
 * isIdxValid
 * Return : 1 jika 0 <= i <= LIST_CAPACITY-1
 */
int isIdxValid(List l, int i);

/*
 * isIdxEff
 * Return : 1 jika 0 <= i <= nEff-1
 */
int isIdxEff(List l, int i);

/*
 * setElmt
 * Prekondisi : l tidak kosong, 0 <= i <= nEff-1
 * F.S.       : elemen ke-i bernilai v
 */
void setElmt(List *l, int i, ElType v);


/* ==== OPERASI PENCARIAN / ARRAY SEARCHING ====*/

/*
 * indexOf — linear search
 * Prekondisi : l, x terdefinisi
 * Return     : indeks elemen pertama yang bernilai x,
 *              IDX_UNDEF jika tidak ada
 */
int indexOf(List l, ElType x);

/*
 * binarySearch — HARUS dipakai setelah sortAscending
 * Prekondisi : list sudah terurut ascending
 * Return     : indeks elemen x, IDX_UNDEF jika tidak ada
 */
int binarySearch(List l, ElType x);


/* ==== OPERASI INSERT/DELETE KE ARRAY ====*/

/*
 * insertFirst
 * I.S. : l terdefinisi, mungkin kosong, belum penuh
 * F.S. : x menjadi elemen pertama, elemen lama bergeser kanan
 */
void insertFirst(List *l, ElType x);

/*
 * insertAt
 * I.S. : l terdefinisi, tidak kosong, belum penuh
 *        idx merupakan indeks lojik yang valid (0..nEff)
 * F.S. : x disisipkan pada indeks idx, elemen setelahnya geser kanan
 */
void insertAt(List *l, ElType x, int idx);

/*
 * insertLast
 * I.S. : l terdefinisi, mungkin kosong, belum penuh
 * F.S. : x menjadi elemen terakhir
 * Catatan: operasi paling sering dipakai untuk tubes (append)
 */
void insertLast(List *l, ElType x);

/*
 * deleteFirst
 * I.S. : l tidak kosong
 * F.S. : e diisi elemen pertama, elemen pertama dihapus,
 *        elemen lain bergeser kiri
 */
void deleteFirst(List *l, ElType *e);

/*
 * deleteAt
 * I.S. : l tidak kosong, idx indeks lojik valid
 * F.S. : e diisi elemen ke-idx, elemen ke-idx dihapus,
 *        elemen setelahnya bergeser kiri
 */
void deleteAt(List *l, int idx, ElType *e);

/*
 * deleteLast
 * I.S. : l tidak kosong
 * F.S. : e diisi elemen terakhir, elemen terakhir dihapus
 */
void deleteLast(List *l, ElType *e);

/* ==== OPERASI PENGGABUNGAN ARRAY ==== */
/*
 * concat
 * Prekondisi : l1, l2 terdefinisi, mungkin kosong
 *              total elemen l1+l2 tidak melebihi LIST_CAPACITY
 * Return     : list baru hasil l1 diikuti l2
 */
List concat(List l1, List l2);

/*
 * clearList
 * F.S. : nEff = 0 (list dikosongkan)
 */
void clearList(List *l);


/* ==== ARRAY SORTING ==== */

/*
 * sortAscending
 * F.S. : elemen list terurut dari kecil ke besar
 */
void sortAscending(List *l);

/*
 * sortDescending
 * F.S. : elemen list terurut dari besar ke kecil
 */
void sortDescending(List *l);

#endif