#ifndef DLL_H
#define DLL_H
#include <iostream>
#include <string>
using namespace std;

struct Driver {
    string nama;
    float rating;
};

typedef Driver infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address next;
    address prev;
};

struct List {
    address first;
    address last;
};

void createList(List &L);
bool isEmpty(List L);
address alokasi(infotype x);
void insertLast(List &L, infotype x);
void deleteFirst(List &L, infotype &x);
void tampil(List L);
void reset(List &L);
void split(List &L, List &A, List &B, float N);

#endif
