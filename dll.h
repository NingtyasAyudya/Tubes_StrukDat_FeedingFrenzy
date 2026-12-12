#ifndef DLL_H_INCLUDED
#define DLL_H_INCLUDED

#define NIL NULL
#include <iostream>
#include <string>

using namespace std;

struct Ikan {
    int id;
    int x;
    int y;
    int bobot;
    char simbol;
};

typedef Ikan infotypeDLL;
typedef struct ElmDLL *addressDLL;

struct ElmDLL {
    infotypeDLL info;
    addressDLL next;
    addressDLL prev;
};

struct ListIkan {
    addressDLL first;
    addressDLL last;
};

void createList(ListIkan &L);
addressDLL allocateDLL(infotypeDLL x);
void insertLast(ListIkan &L, addressDLL P);
void deleteFirst(ListIkan &L, addressDLL &P);
void deleteLast(ListIkan &L, addressDLL &P);
void deleteAfter(addressDLL pred, addressDLL &P);

void deleteNode(ListIkan &L, addressDLL target);
addressDLL findIkanAt(ListIkan L, int x, int y);

#endif
