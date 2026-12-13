#ifndef HOSPITAL_H
#define HOSPITAL_H

#include <iostream>
#include <string>
using namespace std;


// ---------- CHILD: PASIEN (QUEUE) ----------
struct Pasien {
    int idPasien;
    string nama;
    string keluhan;
};

typedef struct elmPasien *adrPasien;

struct elmPasien {
    Pasien info;
    adrPasien next;
};

struct Queue {
    adrPasien head;
    adrPasien tail;
};

// ---------- PARENT : RUANGAN (MULTI LINGKED LIST) ----------
struct Ruangan {
    int idRuang;
    string nama;
    string tipe;
    int kapasitas;
    int totalSelesai;
};

typedef struct elmRuangan *adrRuangan;

struct elmRuangan {
    Ruangan info;
    Queue ditangani;
    Queue antrian;
    adrRuangan next;
};

struct ListRuangan {
    adrRuangan first;
};

void createQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
adrPasien allocatePasien(Pasien x);
void deallocatePasien(adrPasien &P);
void enqueue(Queue &Q, adrPasien P);
void enqueuePrioritas(Queue &Q, adrPasien P);
adrPasien dequeue(Queue &Q);
adrPasien findPasien(Queue Q, int idPasien);
adrPasien removePasien(Queue &Q, int idPasien);
int countQueue(Queue Q);
void printQueue(Queue Q);

void createListRuangan(ListRuangan &L);
bool isEmptyListRuangan(ListRuangan L);
adrRuangan allocateRuangan(Ruangan x);
void deallocateRuangan(adrRuangan &R);
void insertLastRuangan(ListRuangan &L, adrRuangan R);
adrRuangan findRuangan(ListRuangan L, int idRuang);
adrRuangan deleteRuangan(ListRuangan &L, int idRuang);
void printRuangan(adrRuangan R);
void printAllRuangan(ListRuangan L);

bool slotTersedia(adrRuangan R);
void daftarkanPasien(adrRuangan R, adrPasien P, bool darurat);
void isiSlotKosong(adrRuangan R);
adrPasien selesaikanPenanganan(adrRuangan R);
void rujukPasien(ListRuangan &L, adrPasien P, int idTujuan);
adrPasien pasienPulang(adrRuangan R, int idPasien);
bool cariPasienGlobal(ListRuangan L, int idPasien);
void tampilkanRuanganPenuh(ListRuangan L);
bool updateKapasitasKamar(adrRuangan R, int kapasitasBaru);

#endif
