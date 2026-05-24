#ifndef LOAD_H
#define LOAD_H

#include "web_engine.h"

/**
 * @brief Memuat ulang seluruh data aplikasi dari folder tertentu.
 * 
 * @param folder Path folder tujuan
 * @param state Pointer ke state aplikasi
 * @return 1 jika sukses, 0 jika folder tidak ditemukan atau gagal muat
 */
int loadFromFolder(const char *folder, BrowserState *state);

#endif
