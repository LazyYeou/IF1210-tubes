#ifndef LIST_H
#define LIST_H

/**
 * @brief Element type for the list.
 */
typedef int ElType;

#define IDX_UNDEF  -1
#define LIST_CAPACITY  100

/**
 * @brief A basic array-based list structure.
 */
typedef struct {
    ElType contents[LIST_CAPACITY];
    int nEff;
} List;

/**
 * @brief Initializes an empty List.
 * @param l Pointer to the List to create.
 */
void CreateList(List *l);

/**
 * @brief Checks if the list is empty.
 * @param l The list to check.
 * @return SUCCESS if empty, FAILURE otherwise.
 */
int isEmpty(List l);

/**
 * @brief Checks if the list is full.
 * @param l The list to check.
 * @return SUCCESS if full, FAILURE otherwise.
 */
int isFull(List l);

/**
 * @brief Gets the number of effective elements in the list.
 * @param l The list to measure.
 * @return The effective length.
 */
int length(List l);

/**
 * @brief Gets the element at a specific logical index.
 * @param l The list to retrieve from.
 * @param i The logical index.
 * @return The element at index i.
 */
ElType getElmt(List l, int i);

/**
 * @brief Checks if a given index is within capacity limits.
 * @param i The index to check.
 * @return SUCCESS if valid, FAILURE otherwise.
 */
int isIdxValid(int i);

/**
 * @brief Checks if a given index is within effective elements limits.
 * @param l The list to check against.
 * @param i The index to check.
 * @return SUCCESS if valid and effective, FAILURE otherwise.
 */
int isIdxEff(List l, int i);

/**
 * @brief Sets the value of an element at a specific logical index.
 * @param l Pointer to the list.
 * @param i The index to update.
 * @param v The new value.
 */
void setElmt(List *l, int i, ElType v);

/**
 * @brief Searches linearly for an element in the list.
 * @param l The list to search.
 * @param x The element to find.
 * @return The index of the element if found, IDX_UNDEF otherwise.
 */
int indexOf(List l, ElType x);

/**
 * @brief Performs a binary search on a sorted list.
 * @param l The list to search (must be sorted ascending).
 * @param x The element to find.
 * @return The index of the element if found, IDX_UNDEF otherwise.
 */
int binarySearch(List l, ElType x);

/**
 * @brief Inserts an element at the beginning of the list.
 * @param l Pointer to the list.
 * @param x The element to insert.
 */
void insertFirst(List *l, ElType x);

/**
 * @brief Inserts an element at a specific index in the list.
 * @param l Pointer to the list.
 * @param x The element to insert.
 * @param idx The index where insertion will occur.
 */
void insertAt(List *l, ElType x, int idx);

/**
 * @brief Inserts an element at the end of the list.
 * @param l Pointer to the list.
 * @param x The element to insert.
 */
void insertLast(List *l, ElType x);

/**
 * @brief Deletes the first element of the list.
 * @param l Pointer to the list.
 * @param e Pointer to store the deleted element.
 */
void deleteFirst(List *l, ElType *e);

/**
 * @brief Deletes an element at a specific index in the list.
 * @param l Pointer to the list.
 * @param idx The index of the element to delete.
 * @param e Pointer to store the deleted element.
 */
void deleteAt(List *l, int idx, ElType *e);

/**
 * @brief Deletes the last element of the list.
 * @param l Pointer to the list.
 * @param e Pointer to store the deleted element.
 */
void deleteLast(List *l, ElType *e);

/**
 * @brief Concatenates two lists into a new one.
 * @param l1 The first list.
 * @param l2 The second list.
 * @return A new concatenated List.
 */
List concat(List l1, List l2);

/**
 * @brief Clears the entire list.
 * @param l Pointer to the list to clear.
 */
void clearList(List *l);

/**
 * @brief Sorts the list elements in ascending order.
 * @param l Pointer to the list to sort.
 */
void sortAscending(List *l);

/**
 * @brief Sorts the list elements in descending order.
 * @param l Pointer to the list to sort.
 */
void sortDescending(List *l);

#endif