# Two Point Hospital: Patient Queue

Tugas Besar Struktur Data, Semester Ganjil 2026/2027, Telkom University.
Kelompok 5, kelas DS-49-02.

## Deskripsi Proyek

Program ini mereplikasi mekanik **Patient Queue** dari game Two Point Hospital dalam bentuk aplikasi console C++.
Rumah sakit punya beberapa ruangan, dan setiap ruangan mengatur pasiennya sendiri dalam dua antrian:
pasien yang sedang ditangani dan pasien yang menunggu giliran.

- Ruangan biasa (GP's Office, General Diagnosis, Pharmacy) menangani 1 pasien dalam satu waktu.
- Ward menangani beberapa pasien sekaligus sesuai jumlah ranjangnya.
- Saat pasien selesai ditangani, pasien terdepan di antrian otomatis masuk.
- Pasien yang selesai bisa dirujuk ke ruangan lain atau pulang.
- Pasien darurat masuk ke depan antrian.
- Kapasitas ruangan bisa diubah setelah ruangan dibuat.

Data hanya disimpan selama program berjalan.

## Fitur

| Menu | Fitur |
| --- | --- |
| 1 | Tambah ruangan (ID tidak boleh dobel, Ward mengisi jumlah ranjang) |
| 2 | Hapus ruangan (ditolak kalau masih ada pasien) |
| 3 | Lihat semua ruangan beserta pasien ditangani dan antriannya |
| 4 | Daftarkan pasien |
| 5 | Daftarkan pasien darurat (masuk ke depan antrian) |
| 6 | Selesaikan penanganan pasien, lalu rujuk atau pulangkan |
| 7 | Cari pasien berdasarkan ID |
| 8 | Pasien meninggalkan antrian |
| 9 | Cek ruangan yang penuh dan masih ada antriannya |
| 10 | Update kapasitas ruangan (pasien di antrian langsung mengisi slot baru, ditolak kalau lebih kecil dari pasien yang sedang ditangani) |
| 0 | Keluar |

## Struktur Data

| Struktur data | Jenis | Dipakai untuk |
| --- | --- | --- |
| Queue | Linier | Antrian pasien (FIFO): pasien yang datang duluan ditangani duluan |
| Multi Linked List | Nonlinier | Ruangan sebagai parent, pasien sebagai child. Setiap ruangan memegang dua Queue: `ditangani` dan `antrian` |

Semua struktur dibangun manual dengan pointer, tanpa library container (`vector`, `queue`, `list`, dll).

```
ListRuangan L
  first -> [Ruangan] --ditangani--> [Pasien] -> NULL
              |      --antrian----> [Pasien] -> [Pasien] -> NULL
              v next
           [Ruangan] -> ...
```

## Struktur File

| File | Isi |
| --- | --- |
| `hospital.h` | Tipe data bentukan dan deklarasi semua fungsi |
| `hospital.cpp` | Primitif Queue, primitif Multi Linked List, dan subprogram mekanik |
| `main.cpp` | Menu, input pengguna, dan data contoh |
| `tubes.cbp` | File project Code::Blocks |

## Cara Menjalankan

### Code::Blocks
1. Buka file `tubes.cbp`.
2. Tekan **Build and Run** (F9). Setting C++11 sudah diatur di dalam project.

### Terminal (g++)
```
g++ -std=c++11 main.cpp hospital.cpp -o rs
./rs
```
Di Windows, jalankan `rs.exe`.

Saat program dibuka, pilih `y` untuk memuat data contoh (3 ruangan dan 5 pasien) atau `n` untuk mulai dari kosong.

## Anggota Kelompok

| Nama | NIM |
| --- | --- |
| Gadiza Pramatari Kusrahayu | 103052500055 |
| Akmal Nugraha Saputra | 103052500014 |
| Ghitsya Adrilla Bilqisti | 103052500067 |
