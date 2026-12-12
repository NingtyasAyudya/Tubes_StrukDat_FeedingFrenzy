#include "dll.h"

void createList(ListIkan &L) {
    L.first = NIL;
    L.last = NIL;
}

addressDLL allocateDLL(infotypeDLL x) {
    addressDLL P = new ElmDLL;
    P->info = x;
    P->next = NIL;
    P->prev = NIL;
    return P;
}

void insertLast(ListIkan &L, addressDLL P) {
    if (L.first == NIL && L.last == NIL) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void deleteFirst(ListIkan &L, addressDLL &P) {
    if (L.first != NIL) {
        P = L.first;
        if (L.first == L.last) {
            L.first = NIL;
            L.last = NIL;
        } else {
            L.first = P->next;
            L.first->prev = NIL;
            P->next = NIL;
        }
    }
}

void deleteLast(ListIkan &L, addressDLL &P) {
    if (L.last != NIL) {
        P = L.last;
        if (L.first == L.last) {
            L.first = NIL;
            L.last = NIL;
        } else {
            L.last = P->prev;
            L.last->next = NIL;
            P->prev = NIL;
        }
    }
}

void deleteAfter(addressDLL pred, addressDLL &P) {
    if (pred != NIL && pred->next != NIL) {
        P = pred->next;
        pred->next = P->next;
        if (P->next != NIL) {
            P->next->prev = pred;
        }
        P->prev = NIL;
        P->next = NIL;
    }
}

void deleteNode(ListIkan &L, addressDLL target) {
    if (target == NIL) return;
    addressDLL P;
    if (target == L.first) {
        deleteFirst(L, P);
    } else if (target == L.last) {
        deleteLast(L, P);
    } else {
        deleteAfter(target->prev, P);
    }
    delete P;
}

addressDLL findIkanAt(ListIkan L, int x, int y) {
    addressDLL P = L.first;
    while (P != NIL) {
        if (P->info.x == x && P->info.y == y) {
            return P;
        }
        P = P->next;
    }
    return NIL;
}
