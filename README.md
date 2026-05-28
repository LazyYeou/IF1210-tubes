# if1210-2026-tubes-template

Template Tugas Besar IF1210 Algoritma dan Pemrograman 1 2026

## Struktur Folder

```text
├── config
│   ├── config.txt
│   ├── linked_pages.csv
│   └── web_pages.csv
├── doc
│   └── IF1210_LaporanTB_MS1_K02-A.pdf
├── header
|   ├── advanced_search.h
│   ├── browser_nav.h
│   ├── config.h
│   ├── download.h
│   ├── file_parser.h
│   ├── input_validation.h
│   ├── list.h
│   ├── load.h
│   ├── map.h
│   ├── matrix.h
│   ├── page_management.h
│   ├── queue.h
│   ├── save.h
│   ├── search.h
│   ├── set.h
│   ├── stack.h
│   ├── tab.h
│   ├── tab_list.h
│   ├── types.h
│   ├── web_engine.h
│   └── web_graph.h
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
