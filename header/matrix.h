#ifndef MATRIX_H
#define MATRIX_H

#include <stdio.h>
#include <stdbool.h> // kalau pakai "bolean.h" kaya praktikum biasanya harus bikin file headernya dulu, trus tinggal ganti output dri bool ke boolean

#define ROW_CAP 100
#define COL_CAP 100

typedef int ElType;
typedef struct {
    ElType buffer[ROW_CAP][COL_CAP];
    int rowEff;
    int colEff;
} Matrix;

/*{ ********** DEFINISI PROTOTIPE PRIMITIF ********** }
{ *** Konstruktor membentuk Matrix *** } */

void CreateMatrix (Matrix *m,int nRows,int nCols);
/*{ Membentuk sebuah Matrix “kosong” berukuran nRows x nCols di
“ujung kiri” memori }
{ I.S. nRows dan nCols adalah valid untuk memori matriks yang
dibuat }
{ F.S. sebuah matriks m sesuai dengan def di atas terbentuk }
*/

/*{ *** Untuk sebuah matriks m yang terdefinisi: *** }*/
int getRowEff(Matrix m);
//{ Mengirimkan jumlah baris Matriks m }
int getCollEff(Matrix m);
//{ Mengirimkan jumlah kolom Matriks m }

bool isMatrixIdxValid(int i, int j);
/*{ Mengirimkan true jika i, j adalah indeks yang valid sesuai kapasitas
maksimum sebuah Matrix, ROW_CAP dan COL_CAP }
*/
bool isIdxEff(Matrix m,int i,int j);
//{ Mengirimkan true jika i, j adalah indeks efektif bagi m }

ElType getElmt(Matrix m,int i,int j);
//{ Mengirimkan elemen m dg nomor baris i dan nomor kolom j }


//{ *** Operasi mengubah nilai elemen matriks: Set / Assign *** }
void setRowEff(Matrix *m, int nRows);
/*{ I.S. m sudah terdefinisi }
{ F.S. Nilai m.rowEff diisi dengan nRows, }
*/
void setColEff(Matrix *m, int nCols);
/*{ I.S. m sudah terdefinisi }
{ F.S. Nilai m.colEff diisi dengan nCols }
 */
void setElmt (Matrix *m, int i, int j, ElType x);
/*{ I.S. m sudah terdefinisi }
{ F.S. m(i,j) bernilai x }
{ Proses: Mengisi m(i,j) dengan x }
*/

//{ ********** Assignment Matrix ********** }
void copyMatrix(Matrix m, Matrix *n);
//{ Melakukan assignment target ← source }

void readMatrix (Matrix *m);
/*{ I.S. sembarang }
{ F.S. Ukuran efektif dan semua elemen m terdefinisi }
{ Proses: Membaca masukan ukuran baris dan kolom efektif
 dari keyboard dan melakukan CreateMatrix dan
 mengisi nilai efektifnya.
 Mengisi elemen m dengan pembacaan dari keyboard secara
 secara traversal per baris. }
*/
bool isMatrixEqual(Matrix m1, Matrix m2);
/*{ Mengirimkan true jika m1 = m2, yaitu ukuran efektif m1 dan m2 sama dan
untuk setiap i,j yang merupakan indeks baris dan kolom, m1[i,j]=m2[i,j] }
*/
bool isSparse (Matrix m);
/*{ Mengirimkan true jika m adalah matriks sparse: matriks “jarang” dengan
 definisi: hanya maksimal 5% dari memori matriks yang efektif bukan
 bernilai 0 }
*/
Matrix transpose (Matrix m);
/*{ Menghasilkan transpose dari m yaitu setiap elemen m[i,j] ditukar
nilainya dengan elemen m[j,i] }
*/
#endif
