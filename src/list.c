#include "../header/list.h"
#include <stdio.h>
#include "../header/config.h"

/* ===== KONSTRUKTOR ===== */
void CreateList(List *l) {
    l->nEff = 0;
}

/* ===== SELEKTOR ===== */
int isEmpty(List l) {
    return (l.nEff == 0) ? SUCCESS : FAILURE;
}

int isFull(List l) {
    return (l.nEff == LIST_CAPACITY) ? SUCCESS : FAILURE;
}

int length(List l) {
    return l.nEff;
}

ElType getElmt(List l, int i) {
    return l.contents[i];
}

int isIdxValid( int i) {
    return (0 <= i && i < LIST_CAPACITY) ? SUCCESS : FAILURE;
}

int isIdxEff(List l, int i) {
    return (0 <= i && i < l.nEff) ? SUCCESS : FAILURE;
}

void setElmt(List *l, int i, ElType v) {
    if (isIdxValid(i)) {
        l->contents[i] = v;
    } else {
        printf("Index tidak Valid");
    }
}

/* ==== OPERASI PENCARIAN / ARRAY SEARCHING ====*/
int indexOf(List l, ElType x) {
    int i = 0;
    while (i < l.nEff && l.contents[i] != x) {
        i++;
    }
    if (i < l.nEff) return i;
    return IDX_UNDEF;
}

int binarySearch(List l, ElType x) {
    int lo  = 0;
    int hi  = l.nEff - 1;

    while (lo <= hi) {
        int mid = lo + (hi - lo) / 2;

        if (l.contents[mid] == x) return mid;
        if (l.contents[mid] < x) {
            lo = mid + 1;
        } else {
            hi = mid - 1;
        }
    }
    return IDX_UNDEF;
}

/* ==== OPERASI INSERT/DELETE KE ARRAY ====*/
void insertFirst(List *l, ElType x) {
    int i;
    for (i = l->nEff; i > 0; i--) {
        l->contents[i] = l->contents[i - 1];
    }
    l->contents[0] = x;
    l->nEff++;
}

void insertAt(List *l, ElType x, int idx) {
    int i;
    for (i = l->nEff; i > idx; i--) {
        l->contents[i] = l->contents[i - 1];
    }
    l->contents[idx] = x;
    l->nEff++;
}

void insertLast(List *l, ElType x) {
    l->contents[l->nEff] = x;
    l->nEff++;
}


void deleteFirst(List *l, ElType *e) {
    *e = l->contents[0];
    int i;
    for (i = 0; i < l->nEff - 1; i++) {
        l->contents[i] = l->contents[i + 1];
    }
    l->nEff--;
}

void deleteAt(List *l, int idx, ElType *e) {
    *e = l->contents[idx];
    int i;
    for (i = idx; i < l->nEff - 1; i++) {
        l->contents[i] = l->contents[i + 1];
    }
    l->nEff--;
}

void deleteLast(List *l, ElType *e) {
    l->nEff--;
    *e = l->contents[l->nEff];
}

/* ==== OPERASI PENGGABUNGAN ARRAY ==== */
List concat(List l1, List l2) {
    List result;
    CreateList(&result);
    int i;
    for (i = 0; i < l1.nEff; i++) {
        insertLast(&result, l1.contents[i]);
    }
    for (i = 0; i < l2.nEff; i++) {
        insertLast(&result, l2.contents[i]);
    }
    return result;
}

void clearList(List *l) {
    l->nEff = 0;
}

/* ==== ARRAY SORTING ==== */

void sortAscending(List *l) {
    int i, j;
    ElType key;
    for (i = 1; i < l->nEff; i++) {
        key = l->contents[i];
        j   = i - 1;
        while (j >= 0 && l->contents[j] > key) {
            l->contents[j + 1] = l->contents[j];
            j--;
        }
        l->contents[j + 1] = key;
    }
}

void sortDescending(List *l) {
    int i, j;
    ElType key;
    for (i = 1; i < l->nEff; i++) {
        key = l->contents[i];
        j   = i - 1;
        while (j >= 0 && l->contents[j] < key) {
            l->contents[j + 1] = l->contents[j];
            j--;
        }
        l->contents[j + 1] = key;
    }
}