# TUBES IF1210 - KELOMPOK K02A 
# NGOWSER

NGOWSER (Ngawi Browser) adalah sebuah proyek yang bertujuan untuk mengembangkan sebuah web browser sederhana menggunakan bahasa pemrograman C. Proyek ini mencakup berbagai fitur dasar seperti manajemen tab, navigasi halaman, pencarian, pengelolaan halaman web, dan masih banyak lagi.

## Daftar Fitur

| Kode | Fitur | Status |
| --- | --- | --- |
| E01 | Format URL | Selesai |
| E02 | Numerik | Selesai |
| F00 | Rencana Implementasi | Selesai |
| F01 | Discover | Selesai |
| F02 | Search | Selesai |
| F03 | Open Page | Selesai | |
| F04 | Caching | Selesai | |
| F05 | Page Management | Selesai | |
| F06 | Tabs | Selesai | |
| F07 | Back / Forward | Selesai | |
| F08 | Tabs History | Selesai | |
| F09 | Web Graph | Selesai |
| F10 | Download Manager | Selesai |
| F11 | Exit | Selesai |
| D01 | Web Graph | Selesai |
| D02 | Download Manager | Selesai |
| D03 | Load | Selesai |
| D04 | Save | Selesai |
| D05 | Exit | Selesai |
| B01 | Git Best Practices | Selesai |
| B02 | Global History | Tidak Selesai
| B03 | Advanced Search | Selesai |
| B04 | Bookmark Manager | Tidak Selesai |

## Pembagian Tugas

| NIM | Nama | Tugas |
| --- | --- | --- |
| 13525096 | Muhammad Ridwan Nasir Firdaus | F00 (ADT WebPage dan Set), F01 (Discover), F06 (Tabs), F07 (Back/Forward), F08 (Tabs History), D03 (Save), D04 (Load), D05 (Exit), Parser, Command Handler, Files Integration |
| 13525064 | Matthew Evan Kurniawan | F00 (ADT list), F03 (Open Page), F09 (Web Graph), D01 (Web Graph), B03 (Advanced Search), B04 (Bookmark Manager), E01 (Format URL), E02 (Numerik) |
| 13525006 | Muhammad Rafiandhi Suryadinata | FXX |
| 13525072 | Fahrezy Fitriansyah | FXX |
| 13525036 | Dylan Frederico Ketaren | FXX |




## Struktur Folder

```text
├── config
│ ├── config.txt
│ ├── linked_pages.csv
│ └── web_pages.csv
├── doc
| ├── IF1210_LaporanTB_MS1_K02-A.pdf
│ └── IF1210_LaporanTB_MS2_K02-A.pdf
├── header
| ├── advanced_search.h
│ ├── browser_nav.h
│ ├── config.h
│ ├── download.h
│ ├── file_parser.h
│ ├── input_validation.h
│ ├── list.h
│ ├── load.h
│ ├── map.h
│ ├── matrix.h
│ ├── page_management.h
│ ├── queue.h
│ ├── save.h
│ ├── search.h
│ ├── set.h
│ ├── stack.h
│ ├── tab.h
│ ├── tab_list.h
│ ├── types.h
│ ├── web_engine.h
│ └── web_graph.h
├── Makefile
├── README.md
└── src
├── advanced_search.c
├── browser_nav.c
├── download.c
├── file_parser.c
├── input_validation.c
├── list.c
├── load.c
├── main.c
├── map.c
├── matrix.c
├── page_management.c
├── queue.c
├── random_gen.c
├── save.c
├── search.c
├── set.c
├── stack.c
├── tab.c
├── tab_list.c
├── web_engine.c
└── web_graph.c
```


## Persyaratan

Pastikan sistem Anda sudah terinstal:
- **gcc** (GNU Compiler Collection) - untuk kompilasi program C
- **make** - untuk automasi build process

Untuk mengecek apakah sudah terinstal, jalankan:
```bash
gcc --version
make --version
```

## How to Run

### Build Program
Untuk mengkompilasi program:
```bash
make build
```
atau cukup:
```bash
make
```

### Run Program
Untuk build dan menjalankan program:
```bash
make run
```

### Clean Build
Untuk menghapus hasil kompilasi:
```bash
make clean
```
