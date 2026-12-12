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


