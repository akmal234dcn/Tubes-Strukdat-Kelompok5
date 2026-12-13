# Commit Log: Two Point Hospital (Patient Queue)

Kelompok 5, DS-49-02. Catatan perkembangan program dari awal sampai versi final.


| Tanggal | Anggota | Commit | Pesan commit | Perubahan |
| --- | --- | --- | --- | --- |
| 12 Des 18:02 | Akmal | `8d3f3a1` | Inisialisasi proyek Code::Blocks | Menambahkan README, .gitignore, tubes.cbp, dan kerangka kosong hospital.h, hospital.cpp, main.cpp. |
| 12 Des 19:38 | Akmal | `39fd6e2` | Define Pasien and Queue structures | Menambahkan struct child: Pasien, elmPasien, dan Queue. |
| 13 Des 00:54 | Ghitsya | `df59474` | Define Ruangan and ListRuangan structures | Menambahkan struct parent: Ruangan, elmRuangan, dan ListRuangan. |
| 13 Des 00:56 | Ghitsya | `829bf05` | Add comments for Ruangan structure in hospital.h | Menambahkan komentar penanda bagian parent. |

### Primitif Queue dan Multi Linked List

| Tanggal | Anggota | Commit | Pesan commit | Perubahan |
| --- | --- | --- | --- | --- |
| 12 Des 18:47 | Gadiza | `e153ab6` | Add queue management functions to hospital.h | Menambahkan prototipe primitif Queue. |
| 13 Des 02:00 | Gadiza | `49713fc` | Add functions for managing room list | Menambahkan prototipe primitif Multi Linked List ruangan. |
| 13 Des 02:22 | Gadiza | `0db658e` | Update hospital.h | Menambahkan prototipe subprogram mekanik (daftar, isi slot, selesai, rujuk, pulang). |
| 13 Des 02:34 | Gadiza | `5446cfa` | Update hospital.cpp | Mengisi primitif Queue: createQueue sampai findPasien. |
| 13 Des 02:57 | Akmal | `6e6b206` | Perbaiki typo elmPasien dan lengkapi primitif Queue | Memperbaiki typo `ElmPasien`, menambahkan removePasien, countQueue, dan printQueue. |
| 13 Des 03:14 | Akmal | `bf21fd7` | Implement multi-linked list for rooms management | Mengisi primitif Multi Linked List ruangan. |

### Subprogram mekanik

| Tanggal | Anggota | Commit | Pesan commit | Perubahan |
| --- | --- | --- | --- | --- |
| 13 Des 11:21 | Ghitsya | `c3203c5` | Add functions to search and display full rooms | Menambahkan prototipe cariPasienGlobal dan tampilkanRuanganPenuh. |
| 13 Des 12:23 | Ghitsya | `982e14d` | Add patient search and display full rooms functionality | Mengisi cariPasienGlobal dan tampilkanRuanganPenuh. |
| 13 Des 15:13 | Gadiza | `0182ccd` | Update hospital.cpp | Mengisi slotTersedia, daftarkanPasien, isiSlotKosong, selesaikanPenanganan, rujukPasien, dan pasienPulang. |

### Fitur update kapasitas ruangan (saran pendampingan Tahap 2)

| Tanggal | Anggota | Commit | Pesan commit | Perubahan |
| --- | --- | --- | --- | --- |
| 13 Des 15:21 | Akmal | `0cedeff` | Add updateKapasitasKamar function to modify room capacity | Mengisi fungsi updateKapasitasKamar. |
| 13 Des 15:22 | Akmal | `d465de7` | Add updateKapasitasKamar function declaration | Menambahkan prototipe updateKapasitasKamar. |
| 13 Des 15:24 | Akmal | `27215b2` | Add feature to update room capacity in README | Menambahkan menu 10 ke README. |

### Menu program (main.cpp)

| Tanggal | Anggota | Commit | Pesan commit | Perubahan |
| --- | --- | --- | --- | --- |
| 13 Des 15:34 | Akmal | `0dd5eab` | Implement hospital management features in main.cpp | Menambahkan validasi input, data contoh, dan menu 1 sampai 3. |
| 13 Des 15:58 | Akmal | `b010250` | Add patient registration and handling functions | Menambahkan menu 4 sampai 6: daftar pasien, pasien darurat, selesai penanganan. |
| 13 Des 16:31 | Ghitsya | `1b17a9e` | Add patient search and update room capacity features | Menambahkan menu 7 sampai 9 dan menu 10 update kapasitas ruangan. |
| 13 Des 16:41 | Akmal | `d34f9a4` | Update error message for room capacity input | Memperbaiki crash saat ID ruangan tidak ditemukan pada menu 10 dan merapikan pesan kapasitas minimal. |
