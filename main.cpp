#include "hospital.h"

int nextIdPasien = 1;

/* ---------- Helper input ---------- */
int inputInt(string pesan) {
    string s;
    while (true) {
        cout << pesan;
        getline(cin, s);
        bool valid = !s.empty();
        int i = 0;
        if (valid && s[0] == '-') {
            i = 1;
            valid = s.length() > 1;
        }
        for (; valid && i < (int)s.length(); i++) {
            if (s[i] < '0' || s[i] > '9') {
                valid = false;
            }
        }
        if (valid) {
            return stoi(s);
        }
        cout << "Input harus berupa angka." << endl;
    }
}

string inputString(string pesan) {
    string s;
    do {
        cout << pesan;
        getline(cin, s);
    } while (s.empty());
    return s;
}

/* ---------- Data contoh ---------- */
void tambahRuanganContoh(ListRuangan &L, int id, string nama, string tipe, int kapasitas) {
    Ruangan r;
    r.idRuang = id;
    r.nama = nama;
    r.tipe = tipe;
    r.kapasitas = kapasitas;
    r.totalSelesai = 0;
    insertLastRuangan(L, allocateRuangan(r));
}

void tambahPasienContoh(ListRuangan &L, int idRuang, string nama, string keluhan) {
    Pasien p;
    p.idPasien = nextIdPasien++;
    p.nama = nama;
    p.keluhan = keluhan;
    daftarkanPasien(findRuangan(L, idRuang), allocatePasien(p), false);
}

void isiDataContoh(ListRuangan &L) {
    tambahRuanganContoh(L, 101, "GP's Office 1", "GP's Office", 1);
    tambahRuanganContoh(L, 201, "Pharmacy 1", "Pharmacy", 1);
    tambahRuanganContoh(L, 301, "Ward 1", "Ward", 3);

    tambahPasienContoh(L, 101, "Budi", "Lightheadedness");
    tambahPasienContoh(L, 101, "Citra", "Mock Star");
    tambahPasienContoh(L, 101, "Dimas", "Bloaty Head");
    tambahPasienContoh(L, 201, "Eka", "Lightheadedness");
    tambahPasienContoh(L, 301, "Fajar", "Shock Horror");
}

/* ---------- Aksi menu ---------- */
void menuTambahRuangan(ListRuangan &L) {
    Ruangan r;
    r.idRuang = inputInt("ID Ruangan       : ");
    if (findRuangan(L, r.idRuang) != nullptr) {
        cout << "ID ruangan sudah dipakai." << endl;
        return;
    }
    r.nama = inputString("Nama Ruangan     : ");
    cout << "Tipe Ruangan:" << endl;
    cout << "  1. GP's Office" << endl;
    cout << "  2. General Diagnosis" << endl;
    cout << "  3. Pharmacy" << endl;
    cout << "  4. Ward" << endl;
    int tipe = inputInt("Pilih tipe       : ");
    if (tipe == 1) {
        r.tipe = "GP's Office";
    } else if (tipe == 2) {
        r.tipe = "General Diagnosis";
    } else if (tipe == 3) {
        r.tipe = "Pharmacy";
    } else if (tipe == 4) {
        r.tipe = "Ward";
    } else {
        cout << "Tipe tidak valid." << endl;
        return;
    }
    if (r.tipe == "Ward") {
        r.kapasitas = inputInt("Jumlah Ranjang   : ");
        if (r.kapasitas < 1) {
            cout << "Jumlah ranjang minimal 1." << endl;
            return;
        }
    } else {
        r.kapasitas = 1;
    }
    r.totalSelesai = 0;
    insertLastRuangan(L, allocateRuangan(r));
    cout << "Ruangan " << r.nama << " berhasil ditambahkan (kapasitas "
         << r.kapasitas << ")." << endl;
}

void menuHapusRuangan(ListRuangan &L) {
    int id = inputInt("ID Ruangan yang dihapus: ");
    adrRuangan R = findRuangan(L, id);
    if (R == nullptr) {
        cout << "Ruangan tidak ditemukan." << endl;
        return;
    }
    if (!isEmptyQueue(R->ditangani) || !isEmptyQueue(R->antrian)) {
        cout << "Ruangan masih berisi pasien, tidak bisa dihapus." << endl;
        return;
    }
    R = deleteRuangan(L, id);
    cout << "Ruangan " << R->info.nama << " berhasil dihapus." << endl;
    deallocateRuangan(R);
}


void menuDaftarkanPasien(ListRuangan &L, bool darurat) {
    int id = inputInt("ID Ruangan tujuan : ");
    adrRuangan R = findRuangan(L, id);
    if (R == nullptr) {
        cout << "Ruangan tidak ditemukan." << endl;
        return;
    }
    Pasien p;
    p.idPasien = nextIdPasien++;
    p.nama = inputString("Nama Pasien       : ");
    p.keluhan = inputString("Keluhan/Penyakit  : ");
    cout << "ID Pasien otomatis: " << p.idPasien << endl;
    daftarkanPasien(R, allocatePasien(p), darurat);
}

void menuSelesaikanPenanganan(ListRuangan &L) {
    int id = inputInt("ID Ruangan : ");
    adrRuangan R = findRuangan(L, id);
    if (R == nullptr) {
        cout << "Ruangan tidak ditemukan." << endl;
        return;
    }
    adrPasien P = selesaikanPenanganan(R);
    if (P == nullptr) {
        cout << "Tidak ada pasien yang sedang ditangani di ruangan ini." << endl;
        return;
    }
    string jawab = inputString("Rujuk " + P->info.nama + " ke ruangan lain? (y/n): ");
    if (jawab == "y" || jawab == "Y") {
        int idTujuan = inputInt("ID Ruangan tujuan: ");
        rujukPasien(L, P, idTujuan);
    } else {
        cout << P->info.nama << " sembuh dan pulang." << endl;
        deallocatePasien(P);
    }
}

void menuCariPasien(ListRuangan L) {
    int id = inputInt("ID Pasien : ");
    if (!cariPasienGlobal(L, id)) {
        cout << "Pasien tidak ditemukan di ruangan mana pun." << endl;
    }
}

void menuPasienPulang(ListRuangan &L) {
    int idRuang = inputInt("ID Ruangan : ");
    adrRuangan R = findRuangan(L, idRuang);
    if (R == nullptr) {
        cout << "Ruangan tidak ditemukan." << endl;
        return;
    }
    cout << "Antrian saat ini: ";
    printQueue(R->antrian);
    cout << endl;
    int idPasien = inputInt("ID Pasien yang pulang : ");
    adrPasien P = pasienPulang(R, idPasien);
    if (P == nullptr) {
        cout << "Pasien tidak ada di antrian ruangan ini." << endl;
        return;
    }
    cout << P->info.nama << " menunggu terlalu lama dan meninggalkan rumah sakit." << endl;
    deallocatePasien(P);
}


void menuUpdateRuangan(ListRuangan &L){
    int id = inputInt("ID Ruangan yang diupdate: ");
    adrRuangan R = findRuangan(L, id);
    if (R == nullptr){
        cout << "Ruangan tidak ditemukan." << endl;
        return;
    }
    cout << "Kapasitas saat ini: " << R->info.kapasitas
         << " (sedang ditangani: " << countQueue(R->ditangani) << ")" << endl;

    int kapasitas = inputInt("Jumlah kapasitas baru: ");
    if (kapasitas < 1){
        cout << "Kapasitas minimal 1." << endl;
        return;
    }
    if (updateKapasitasKamar(R, kapasitas)) {
        cout << "Kapasitas " << R->info.nama << " berhasil diupdate menjadi "
             << kapasitas << "." << endl;
    } else {
        cout << "Gagal: kapasitas baru lebih kecil dari jumlah pasien yang sedang ditangani ("
             << countQueue(R->ditangani) << ")." << endl;
    }
}


/* ---------- Program utama ---------- */
int main() {
    ListRuangan L;
    createListRuangan(L);

    cout << "========================================" << endl;
    cout << "   TWO POINT HOSPITAL - PATIENT QUEUE   " << endl;
    cout << "========================================" << endl;
    string jawab = inputString("Gunakan data contoh? (y/n): ");
    if (jawab == "y" || jawab == "Y") {
        isiDataContoh(L);
        cout << "Data contoh dimuat." << endl;
    }

    int pilihan;
    do {
        cout << endl;
        cout << "=== MENU RUMAH SAKIT ===" << endl;
        cout << "1. Tambah Ruangan" << endl;
        cout << "2. Hapus Ruangan" << endl;
        cout << "3. Lihat Semua Ruangan & Antrian" << endl;
        cout << "4. Daftarkan Pasien" << endl;
        cout << "5. Daftarkan Pasien Darurat" << endl;
        cout << "6. Selesaikan Penanganan Pasien" << endl;
        cout << "7. Cari Pasien" << endl;
        cout << "8. Pasien Meninggalkan Antrian" << endl;
        cout << "9. Cek Ruangan Penuh" << endl;
        cout << "10.Update Kapasitas Ruangan" << endl;
        cout << "0. Keluar" << endl;
        pilihan = inputInt("Pilihan: ");
        cout << endl;

        if (pilihan == 1) {
            menuTambahRuangan(L);
        } else if (pilihan == 2) {
            menuHapusRuangan(L);
        } else if (pilihan == 3) {
            printAllRuangan(L);
        } else if (pilihan == 4) {
            menuDaftarkanPasien(L, false);
        } else if (pilihan == 5) {
            menuDaftarkanPasien(L, true);
        } else if (pilihan == 6) {
            menuSelesaikanPenanganan(L);
        } else if (pilihan == 7) {
            menuCariPasien(L);
        } else if (pilihan == 8) {
            menuPasienPulang(L);
        } else if (pilihan == 9) {
            tampilkanRuanganPenuh(L);
        } else if (pilihan == 10) {
            menuUpdateRuangan(L);
        } else if (pilihan != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilihan != 0);

    cout << "Program selesai." << endl;
    return 0;
}
