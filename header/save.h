#ifndef SAVE_H
#define SAVE_H

#include "web_engine.h"

/**
 * @brief Mengecek apakah suatu folder ada.
 * 
 * @param path Nama folder
 * @return 1 jika ada, 0 jika tidak
 */
int folderExists(const char *path);

/**
 * @brief Membuat folder baru.
 * 
 * @param path Nama folder
 * @return 1 jika sukses, 0 jika gagal
 */
int createFolder(const char *path);

/**
 * @brief Menyimpan seluruh state aplikasi ke dalam folder tertentu.
 * 
 * @param folder Path folder (diakhiri dengan /)
 * @param state Pointer ke BrowserState
 * @return 1 jika sukses, 0 jika gagal
 */
int saveState(const char *folder, BrowserState *state);

#endif
