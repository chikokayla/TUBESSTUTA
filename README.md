# Pengolahan Data Pesanan Cafe

Tugas Besar Struktur Data - TA 2025/2026 Semester Ganjil

| | |
|---|---|
| **Kelompok** | 7 (Kelas 25-03) |
| **Judul Project** | Pengolahan Data Pesanan Cafe |
| **Tipe MLL** | Multi Linked List Tipe A |
| **Parent** | Pesanan - Single Linked List |
| **Child** | Menu - Single Linked List |
| **Relasi** | Detail Pesanan - Single Linked List pada setiap element parent (hubungan M ke N) |
| **Bahasa / IDE** | C++ / Code::Blocks (`cafe.cbp`) |

## Anggota Kelompok

| No | Nama | NIM |
|----|------|-----|
| 1 | Machiko Kayla Dwi Rianty | 103062500206 |
| 2 | Ananda Putri Zulia Hidayat | 103062500135 |

Dosen pengampu: Hesmi Aria Yanti, S.Kom., M.Kom.
Asisten pembimbing: Riyandi Heri Pitono
Program Studi S1 Teknologi Informasi, Fakultas Informatika, Telkom University

## Desain

Desain UI project: [Google Stitch](https://stitch.google.com/projects/170456312173333453)

## Struktur

- `main.cpp`, `mll.cpp`, `mll.h` - kode program
- `data/` - `menu.txt`, `pesanan.txt`, `detail_pesanan.txt` (dimuat saat program dijalankan)
- `laporan/` - laporan final

## Cara Menjalankan

Buka `cafe.cbp` di Code::Blocks lalu Build and Run, atau:

```
g++ main.cpp mll.cpp -o cafe
./cafe
```

Jalankan dari folder yang berisi `data/`.
