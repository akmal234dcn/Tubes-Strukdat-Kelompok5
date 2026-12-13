#include "hospital.h"

void createQueue(Queue &Q) {
  Q.head = nullptr;
  Q.tail = nullptr;
}

bool isEmptyQueue(Queue Q) {
  return Q.head == nullptr;
}

adrPasien allocatePasien(Pasien x) {
  adrPasien P = new elmPasien;
  P -> info = x;
  P -> next = nullptr;
  return P;
}

void deallocatePasien(adrPasien &P) {
  delete P;
  P = nullptr;
}

void enqueue(Queue &Q, adrPasien P) {
  P -> next = nullptr;
  if (isEmptyQueue(Q)) {
    Q.head = P;
    Q.tail = P;
} else {
  Q.tail -> next = P;
Q.tail = P;
  }
}

void enqueuePrioritas(Queue &Q, adrPasien P) {
    if (isEmptyQueue(Q)) {
        P->next = nullptr;
        Q.head = P;
        Q.tail = P;
    } else {
        P->next = Q.head;
        Q.head = P;
    }
}

adrPasien dequeue(Queue &Q) {
    if (isEmptyQueue(Q)) {
        return nullptr;
    }
    adrPasien P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = nullptr;
        Q.tail = nullptr;
    } else {
        Q.head = Q.head->next;
    }
    P->next = nullptr;
    return P;
}

adrPasien findPasien(Queue Q, int idPasien) {
    adrPasien P = Q.head;
    while (P != nullptr) {
        if (P->info.idPasien == idPasien) {
            return P;
        }
        P = P->next;
    }
    return nullptr;
}



// Mengeluarkan pasien tertentu dari queue (misal pasien pulang)
adrPasien removePasien(Queue &Q, int idPasien) {
    if (isEmptyQueue(Q)) {
        return nullptr;
    }
    if (Q.head->info.idPasien == idPasien) {
        return dequeue(Q);
    }
    adrPasien prec = Q.head;
    while (prec->next != nullptr && prec->next->info.idPasien != idPasien) {
        prec = prec->next;
    }
    if (prec->next == nullptr) {
        return nullptr;
    }
    adrPasien P = prec->next;
    prec->next = P->next;
    if (P == Q.tail) {
        Q.tail = prec;
    }
    P->next = nullptr;
    return P;
}

int countQueue(Queue Q) {
    int n = 0;
    adrPasien P = Q.head;
    while (P != nullptr) {
        n++;
        P = P->next;
    }
    return n;
}

void printQueue(Queue Q) {
    if (isEmptyQueue(Q)) {
        cout << "(kosong)";
        return;
    }
    adrPasien P = Q.head;
    while (P != nullptr) {
        cout << "[" << P->info.idPasien << "] " << P->info.nama;
        if (P->next != nullptr) {
            cout << " -> ";
        }
        P = P->next;
    }
}




/* PRIMITIF MULTI LINKED LIST (RUANGAN) */

void createListRuangan(ListRuangan &L) {
    L.first = nullptr;
}

bool isEmptyListRuangan(ListRuangan L) {
    return L.first == nullptr;
}

adrRuangan allocateRuangan(Ruangan x) {
    adrRuangan R = new elmRuangan;
    R->info = x;
    createQueue(R->ditangani);
    createQueue(R->antrian);
    R->next = nullptr;
    return R;
}

void deallocateRuangan(adrRuangan &R) {
    delete R;
    R = nullptr;
}

void insertLastRuangan(ListRuangan &L, adrRuangan R) {
    if (isEmptyListRuangan(L)) {
        L.first = R;
    } else {
        adrRuangan Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = R;
    }
}

adrRuangan findRuangan(ListRuangan L, int idRuang) {
    adrRuangan R = L.first;
    while (R != nullptr) {
        if (R->info.idRuang == idRuang) {
            return R;
        }
        R = R->next;
    }
    return nullptr;
}

adrRuangan deleteRuangan(ListRuangan &L, int idRuang) {
    if (isEmptyListRuangan(L)) {
        return nullptr;
    }
    adrRuangan R = L.first;
    if (R->info.idRuang == idRuang) {
        L.first = R->next;
        R->next = nullptr;
        return R;
    }
    while (R->next != nullptr && R->next->info.idRuang != idRuang) {
        R = R->next;
    }
    if (R->next == nullptr) {
        return nullptr;
    }
    adrRuangan target = R->next;
    R->next = target->next;
    target->next = nullptr;
    return target;
}

void printRuangan(adrRuangan R) {
    cout << "[" << R->info.idRuang << "] " << R->info.nama
         << " (" << R->info.tipe << ")"
         << " | Ditangani " << countQueue(R->ditangani) << "/" << R->info.kapasitas
         << " | Antrian " << countQueue(R->antrian)
         << " | Selesai " << R->info.totalSelesai << endl;
    cout << "    Ditangani : ";
    printQueue(R->ditangani);
    cout << endl;
    cout << "    Antrian   : ";
    printQueue(R->antrian);
    cout << endl;
}

void printAllRuangan(ListRuangan L) {
    if (isEmptyListRuangan(L)) {
        cout << "Belum ada ruangan." << endl;
        return;
    }
    adrRuangan R = L.first;
    while (R != nullptr) {
        printRuangan(R);
        cout << endl;
        R = R->next;
    }
}









bool cariPasienGlobal(ListRuangan L, int idPasien) {
    adrRuangan R = L.first;
    while (R != nullptr) {
        adrPasien P = findPasien(R->ditangani, idPasien);
        if (P != nullptr) {
            cout << "Pasien [" << P->info.idPasien << "] " << P->info.nama
                 << " | Keluhan: " << P->info.keluhan << endl;
            cout << "Lokasi : " << R->info.nama << endl;
            cout << "Status : sedang ditangani" << endl;
            return true;
        }
        P = R->antrian.head;
        int posisi = 1;
        while (P != nullptr) {
            if (P->info.idPasien == idPasien) {
                cout << "Pasien [" << P->info.idPasien << "] " << P->info.nama
                     << " | Keluhan: " << P->info.keluhan << endl;
                cout << "Lokasi : " << R->info.nama << endl;
                cout << "Status : menunggu, antrian ke-" << posisi << endl;
                return true;
            }
            posisi++;
            P = P->next;
        }
        R = R->next;
    }
    return false;
}


void tampilkanRuanganPenuh(ListRuangan L) {
    adrRuangan R = L.first;
    bool ada = false;
    while (R != nullptr) {
        if (!slotTersedia(R) && !isEmptyQueue(R->antrian)) {
            cout << "- " << R->info.nama << " : " << countQueue(R->antrian)
                 << " pasien menunggu" << endl;
            ada = true;
        }
        R = R->next;
    }
    if (!ada) {
        cout << "Tidak ada ruangan yang penuh. Semua aman." << endl;
    }
}

