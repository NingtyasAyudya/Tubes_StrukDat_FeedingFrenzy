#ifndef TREE_H_INCLUDED
#define TREE_H_INCLUDED

#define NIL NULL
#include <iostream>
#include <string>

using namespace std;

struct TierInfo {
    int batasBobot;
    string kategori;
    char simbol;
};

typedef TierInfo infotypeTree;
typedef struct NodeTree *addressTree;
typedef addressTree BinTree;

struct NodeTree {
    infotypeTree info;
    addressTree left;
    addressTree right;
};

addressTree createNode(infotypeTree x);
void insertBST(BinTree &root, infotypeTree x);

char getSimbolByBobot(BinTree root, int bobot);
bool bisaDimakan(int bobotPemain, int bobotTarget);

#endif
