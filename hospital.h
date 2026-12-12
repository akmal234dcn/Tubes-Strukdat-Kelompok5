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



#endif
