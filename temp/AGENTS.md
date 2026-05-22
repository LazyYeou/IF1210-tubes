# AGENTS.md — Tugas Besar: Web Browser Simulator (C)

## Ringkasan Proyek

Program simulasi web browser berbasis terminal yang ditulis dalam **bahasa C murni** (prosedural/fungsional). Program membaca data halaman web dari file CSV, mendukung navigasi, caching, tab management, download queue, dan manajemen halaman web.

---

## Batasan Keras (WAJIB DIPATUHI)

- **Bahasa: C saja.** Tidak ada C++, Python, dsb.
- **Library yang boleh di-include:** `stdio.h`, `stdlib.h`, `string.h`, `math.h`, `time.h`, `ctype.h`. Library lain harus dikonfirmasi dulu.
- **Dilarang library eksternal** (tidak ada regex.h untuk validasi URL — implementasi manual).
- **Dilarang fungsi random bawaan** (`rand()`, `random()`) — gunakan LCG buatan sendiri untuk F01.
- **Paradigma prosedural/fungsional** — dilarang OOP.
- **Satu `main.c`** — main hanya memanggil fungsi dari modul lain.
- **Tidak ada temporary file** selama runtime. File hanya boleh diakses saat `load` dan `save`.
- **Harus bisa dikompilasi di Linux/Unix via Makefile.**

---

## Struktur File yang Direkomendasikan

```
tubes/
├── Makefile
├── main.c
├── config/
│   ├── web_pages.csv
│   ├── linked_pages.csv
│   └── config.txt
└── src/
    ├── adt/
    │   ├── list.h / list.c          — ADT List (array-based)
    │   ├── linked_list.h / .c       — ADT Linked List
    │   ├── matrix.h / .c            — ADT Matrix (adjacency matrix, MAX_WEB_PAGES x MAX_WEB_PAGES)
    │   ├── set.h / .c               — ADT Set (untuk daftar halaman web)
    │   ├── map.h / .c               — ADT Map (untuk cache URL→content)
    │   ├── stack.h / .c             — ADT Stack (untuk back/forward history per tab)
    │   ├── queue.h / .c             — ADT Queue (untuk download queue)
    │   └── pqueue.h / .c            — ADT Priority Queue (untuk B02 global history, opsional)
    ├── features/
    │   ├── browser.h / browser.c    — State global browser
    │   ├── discover.c               — F01: Discover (LCG)
    │   ├── search.c                 — F02: Search
    │   ├── page.c                   — F03+F04: Open Page + Cache
    │   ├── page_manager.c           — F05: Add/Edit/Delete page
    │   ├── tabs.c                   — F06: Tab management
    │   ├── navigation.c             — F07+F08: Back/Forward + Tab History
    │   ├── webgraph.c               — F09: Web Graph (adjacency matrix)
    │   ├── download.c               — F10: Download Manager
    │   └── file_io.c                — D03+D04: Load/Save CSV & config
    ├── utils/
    │   ├── validator.c              — E01 URL regex manual, E02 numeric validation
    │   ├── string_utils.c           — Helper: split, trim, replace \n, dsb
    │   └── lcg.c                    — LCG random number generator
    └── bonus/
        ├── global_history.c         — B02 (opsional)
        ├── advanced_search.c        — B03 (opsional)
        └── bookmark.c               — B04 (opsional)
```

---

## ADT yang Harus Diimplementasikan

### 1. ADT Set — Daftar Halaman Web (F03)
- Menyimpan semua `WebPage` (id, url, content).
- Operasi: `set_add`, `set_find_by_url`, `set_delete`, `set_size`.
- Implementasi internal: array of struct atau linked list.

### 2. ADT Map — Cache (F04)
- Key: URL string, Value: content string.
- Kapasitas: `CACHE_MAX_AMOUNT` (dari config.txt).
- Operasi: `map_get`, `map_put`, `map_delete`, `map_contains`.
- Eviction policy: **FIFO** (paling sederhana) atau LRU — pilih satu dan konsisten.
- Gunakan Queue internal untuk melacak urutan insert jika FIFO.

### 3. ADT Stack — Back/Forward per Tab (F07)
- Setiap tab punya dua stack: `back_stack` dan `forward_stack`.
- Operasi: `stack_push`, `stack_pop`, `stack_peek`, `stack_is_empty`.

### 4. ADT Queue — Download Manager (F10)
- Kapasitas: `DOWNLOAD_MAX_AMOUNT`.
- Operasi: `queue_enqueue`, `queue_dequeue`, `queue_peek`, `queue_is_full`, `queue_is_empty`.

### 5. ADT Matrix — Web Graph (F09, D01)
- Adjacency matrix `int adj[MAX_WEB_PAGES][MAX_WEB_PAGES]`.
- `MAX_WEB_PAGES` dari config.txt (default 100).
- Index matrix = index halaman di Set.
- Operasi: `graph_add_edge`, `graph_remove_edge`, `graph_get_linked`.

### 6. ADT List — Tab List (F06)
- List of Tab structs.
- Kapasitas: `TABS_MAX_AMOUNT`.

### 7. ADT Linked List — Gunakan untuk salah satu fitur (bebas pilih, contoh: linked pages display, download history).

---

## Struct Penting

```c
/* web_pages.csv */
typedef struct {
    int id;
    char url[256];
    char content[4096];
} WebPage;

/* linked_pages.csv */
typedef struct {
    int id;
    int id_sumber;
    int id_tujuan;
} LinkedPage;

/* Tab */
typedef struct {
    char name[16];          /* "TAB1", "TAB2", ... */
    /* History: array of URL strings dengan pointer posisi */
    char history[MAX_HISTORY][256];
    int history_count;
    int current_index;      /* pointer posisi di history */
} Tab;

/* Download item */
typedef struct {
    char url[256];
    int total_ticks;
    int remaining_ticks;
} DownloadItem;

/* Browser state global */
typedef struct {
    /* Config */
    int CACHE_MAX_AMOUNT;
    int TABS_MAX_AMOUNT;
    int DOWNLOAD_MAX_AMOUNT;
    int MAX_WEB_PAGES;
    /* Data */
    /* Set of WebPage */
    /* Map (cache) */
    /* Tab list */
    /* Download queue */
    /* Web graph matrix */
    int active_tab_index;
    int tab_counter;        /* auto-increment untuk nama tab */
} BrowserState;
```

---

## Alur Program Utama (`main.c`)

```
1. Baca argumen argv[1] sebagai config folder path
2. load(config_folder) → isi BrowserState
3. Loop utama:
   a. Tampilkan prompt (nama tab aktif + halaman aktif jika ada)
   b. Baca input command
   c. Parse command → dispatch ke fungsi yang sesuai
   d. Ulangi sampai exit
4. Pada exit: tawari save (D05)
```

---

## Validasi Input

### E01 — Validasi URL (MANUAL, tanpa regex.h)

Regex yang harus diimplementasikan secara manual:
```
^(?!-)[A-Za-z0-9-]{1,63}(?<!-)(\.[A-Za-z]{2,})+$
```

Artinya:
- Tidak boleh diawali `-`
- Setiap label: karakter `[A-Za-z0-9-]`, panjang 1–63, tidak boleh diakhiri `-`
- Diikuti satu atau lebih `.extension` dengan minimal 2 huruf
- Contoh valid: `mysteryshack.com`, `six.itb.ac.id`
- Contoh tidak valid: `-bad.com`, `no_underscore.com`, `a.b` (extension 1 huruf)

Implementasi: fungsi `int is_valid_url(const char *url)` di `validator.c`.

### E02 — Validasi Numerik
- Bilangan bulat positif, maksimal 6 digit (nilai 1–999999).
- Fungsi: `int is_valid_number(const char *s, int *out_val)`.

---

## Fitur per Command — Ringkasan Implementasi

| Command | Fungsi | ADT Terlibat |
|---|---|---|
| `discover` | Tampil 5 URL acak via LCG | Set, LCG |
| `search <query>` | Prefix match URL | Set |
| `open <url>` | Buka halaman, cek cache | Set, Map (cache), Matrix (linked pages), Stack (history) |
| `home` | Keluar dari mode halaman | - |
| `back [X]` | Navigasi mundur | Stack per Tab |
| `forward [X]` | Navigasi maju | Stack per Tab |
| `view_tab_history` | Tampil history tab aktif | Tab.history array |
| `openlinked <x>` | Buka linked page by index | Matrix |
| `add_page <url>` | Tambah halaman baru | Set, Matrix, Map (invalidate) |
| `edit_page <url>` | Edit konten/linked pages | Set, Matrix, Map (update) |
| `delete_page <url>` | Hapus halaman | Set, Matrix, Map (evict) |
| `newtab` | Buat tab baru | Tab List |
| `closetab` | Tutup tab aktif | Tab List |
| `checktab` | Lihat daftar tab | Tab List |
| `prevtab <X>` / `nexttab <X>` | Pindah tab | Tab List |
| `download <url>` | Tambah ke download queue | Queue |
| `tick` | Majukan 1 langkah download | Queue |
| `load <folder/>` | Load ulang dari CSV | File I/O, semua ADT |
| `save <folder/>` | Simpan ke CSV | File I/O |
| `exit` | Keluar + tawari save | - |

---

## Implementasi LCG (F01)

```c
/* lcg.c */
static unsigned long lcg_state = 12345; /* seed awal, bisa diubah */

void lcg_seed(unsigned long seed) {
    lcg_state = seed;
}

/* Parameter LCG standar (glibc): m=2^31, a=1103515245, c=12345 */
unsigned long lcg_next(void) {
    lcg_state = (1103515245UL * lcg_state + 12345UL) & 0x7fffffffUL;
    return lcg_state;
}

/* Pilih X indeks unik acak dari range [0, n) */
void lcg_sample(int n, int k, int *out);
```

---

## Format File

### `web_pages.csv`
```
id,web_url,content
1,"mysteryshack.com","Baris pertama\nBaris kedua"
```
- Kolom `content` **selalu** diapit `"..."`.
- Newline di dalam content direpresentasikan sebagai literal `\n` (dua karakter backslash-n), bukan newline asli.
- Saat parsing: ganti `\n` → `\n` (actual newline) untuk ditampilkan.
- Saat writing (save): ganti actual newline → `\n` literal.

### `linked_pages.csv`
```
id,id_sumber,id_tujuan
1,1,2
```

### `config.txt`
```
CACHE_MAX  TABS_MAX  DOWNLOAD_MAX  MAX_WEB_PAGES
jumlah_tab  active_tab_index
TAB_NAME  history_count  current_history_index
url1 url2 ... (spasi-separated, sejumlah history_count)
... (ulangi 2 baris terakhir untuk setiap tab)
```

---

## Formula Download Ticks (F10)

```
N = floor(length(URL) / 5) + 2
```
Contoh: `youtube.com` → 11 karakter → `floor(11/5) + 2 = 2 + 2 = 4` ticks.
Contoh di spec: `youtube.com` → 5 ticks (berarti `floor(11/5)+2`... cek kembali, gunakan floor(len/5)+2).

> ⚠️ Cek ulang contoh di spesifikasi: "youtube.com (5 ticks)". Panjang "youtube.com" = 11. `floor(11/5)+2 = 4`. Ada ketidaksesuaian dengan contoh — **ikuti formula di spec (`N = floor(len/5) + 2`)**, bukan contohnya. Konfirmasi ke asisten jika perlu.

---

## Output File Download (D02)

- Nama file: URL tanpa TLD extension (`.com`, `.edu`, `.id`, dll) + `.txt`
- Contoh: `youtube.com` → `youtube.txt`
- Isi file: konten halaman web tersebut.
- Tulis ke working directory atau folder yang ditentukan.

---

## Konsistensi Data (F05 — Penting!)

Saat `add_page`:
1. Tambah ke Set (WebPage baru, id = max_id + 1).
2. Tambah edge ke Matrix jika ada linked pages baru.
3. Cache tidak perlu diupdate (halaman baru belum pernah diakses).

Saat `edit_page`:
1. Update konten di Set.
2. Hapus semua edge lama dari node ini di Matrix.
3. Tambah edge baru sesuai linked pages baru.
4. **Update cache** jika URL ada di cache (agar tidak stale).

Saat `delete_page`:
1. Hapus dari Set.
2. Hapus semua edge dari **dan ke** node ini di Matrix (hindari dead links).
3. **Evict dari cache** jika ada.
4. Update id halaman lain jika perlu (atau pakai soft-delete dengan flag).

---

## Tips Implementasi

1. **Parser command:** gunakan `sscanf` atau manual split by space. Normalkan case jika perlu (command case-insensitive? — cek spec, sepertinya tidak disebutkan, aman buat case-sensitive).
2. **String `\n` di CSV:** saat membaca, scan untuk `\n` literal (backslash + 'n') dan ganti dengan `'\n'` (char 10).
3. **Adjacency Matrix index:** karena id halaman bisa tidak contiguous setelah delete, pertimbangkan mapping `id → index` menggunakan array atau simple linear search.
4. **Tab counter:** variabel global `int tab_counter` yang increment setiap `newtab`, tidak pernah reset meski tab dihapus (TAB1, TAB2, TAB3 → hapus TAB2 → newtab → TAB4).
5. **History di Tab:** gunakan array fixed-size dengan `current_index`. Back = decrement, Forward = increment. Saat `open` manual → potong semua setelah `current_index`, append URL baru.
6. **Mode halaman:** flag global `int in_page_mode` — saat aktif, hanya terima: `home`, `back`, `forward`, `back <X>`, `forward <X>`, `openlinked <X>`.

---

## Makefile Minimal

```makefile
CC = gcc
CFLAGS = -Wall -Wextra -std=c99
CONFIG_FOLDER ?= config/
APP = main

SRCS = main.c src/adt/list.c src/adt/linked_list.c src/adt/matrix.c \
       src/adt/set.c src/adt/map.c src/adt/stack.c src/adt/queue.c \
       src/features/browser.c src/features/discover.c src/features/search.c \
       src/features/page.c src/features/page_manager.c src/features/tabs.c \
       src/features/navigation.c src/features/webgraph.c src/features/download.c \
       src/features/file_io.c \
       src/utils/validator.c src/utils/string_utils.c src/utils/lcg.c

OBJS = $(SRCS:.c=.o)

all: $(APP)

$(APP): $(OBJS)
	$(CC) $(CFLAGS) -o $@ $^

run: $(APP)
	./$(APP) $(CONFIG_FOLDER)

clean:
	rm -f $(OBJS) $(APP)
```

---

## Urutan Pengerjaan yang Disarankan

1. **Setup:** Makefile + struktur folder + header guards semua ADT.
2. **ADT dasar:** `set`, `map`, `stack`, `queue`, `matrix` (bisa paralel per orang).
3. **File I/O:** `load` dari CSV + config.txt (tanpa ini semua feature tidak bisa ditest).
4. **F03 + F04:** Open page + cache (core feature).
5. **F02:** Search.
6. **F01:** Discover + LCG.
7. **F05:** Add/Edit/Delete page.
8. **F06 + F07 + F08:** Tabs + Back/Forward + Tab History.
9. **F09:** Web Graph + `openlinked`.
10. **F10:** Download Manager + tick.
11. **D03 + D04 + D05:** Load/Save/Exit dengan save prompt.
12. **Validasi E01 + E02** (bisa dikerjakan paralel dari awal).
13. **Bonus** (B01–B04, BXX) — hanya jika semua di atas sudah stabil.

---

## Checklist Validasi Sebelum Submit

- [ ] Kompilasi bersih di Linux/Unix (tidak ada warning fatal)
- [ ] `make run` bekerja dengan `CONFIG_FOLDER` default
- [ ] `make run CONFIG_FOLDER=custom/` bekerja
- [ ] URL validation E01 tanpa regex.h
- [ ] LCG tanpa rand()/random()
- [ ] Cache eviction bekerja saat penuh
- [ ] Tab counter tidak reset setelah closetab
- [ ] History forward terpotong saat open manual
- [ ] Delete page membersihkan cache DAN semua edges di graph
- [ ] Format CSV output benar (newline → `\n` literal, content dalam quotes)
- [ ] Tidak ada temporary file selama runtime
- [ ] Satu main() saja