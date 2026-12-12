#include "hospital.h"

void createQueue(Queue &Q) {
  Q.head = nullptr;
  Q.tail = nullptr;
}

bool isEmptyQueue(Queue Q) {
  return Q.head == nullptr;
}

adrPasien allocatePasien(Pasien x) {
  adrPasien P = new ElmPasien;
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



