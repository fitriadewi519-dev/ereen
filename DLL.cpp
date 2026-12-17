#include "DLL.h"

void createList(List &L) {
    L.first = NULL;
    L.last = NULL;
}

bool isEmpty(List L) {
    return L.first == NULL;
}

address alokasi(infotype x) {
    address P = new Node;
    P->info = x;
    P->next = NULL;
    P->prev = NULL;
    return P;
}

void insertLast(List &L, infotype x) {
    address P = alokasi(x);
    if (isEmpty(L)) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteFirst(List &L, infotype &x) {
    if (!isEmpty(L)) {
        address P = L.first;
        x = P->info;
        if (L.first == L.last) {
            L.first = NULL;
            L.last = NULL;
        } else {
            L.first = P->next;
            L.first->prev = NULL;
            P->next = NULL;
        }
        delete P;
    }
}

void tampil(List L) {
    if (isEmpty(L)) {
        cout << "List kosong" << endl;
    } else {
        address P = L.first;
        int i = 1;
        while (P != NULL) {
            cout << i << ". " << P->info.nama << " | rating: " << P->info.rating << endl;
            P = P->next;
            i++;
        }
    }
}

void reset(List &L) {
    float total = 0;
    int jumlah = 0;
    infotype x;
    while (!isEmpty(L)) {
        deleteFirst(L, x);
        cout << "Dikeluarkan: " << x.nama << " | rating: " << x.rating << endl;
        total += x.rating;
        jumlah++;
    }
    if (jumlah > 0) {
        cout << "Rata-rata rating: " << total / jumlah << endl;
    } else {
        cout << "Tidak ada data" << endl;
    }
}

void split(List &L, List &A, List &B, float N) {
    infotype x;
    while (!isEmpty(L)) {
        deleteFirst(L, x);
        if (x.rating < N) {
            insertLast(A, x);
        } else {
            insertLast(B, x);
        }
    }
}
