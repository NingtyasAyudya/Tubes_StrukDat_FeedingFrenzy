#include "tree.h"

addressTree createNode(infotypeTree x) {
    addressTree N = new NodeTree;
    N->info = x;
    N->left = NIL;
    N->right = NIL;
    return N;
}

void insertBST(BinTree &root, infotypeTree x) {
    if (root == NIL) {
        root = createNode(x);
    } else {
        if (x.batasBobot < root->info.batasBobot) {
            insertBST(root->left, x);
        } else {
            insertBST(root->right, x);
        }
    }
}

char getSimbolByBobot(BinTree root, int bobot) {
    if (root == NIL) return 'o';

    if (bobot <= 6) {
        if (root->left != NIL) return root->left->info.simbol;
        return 'o';
    } else if (bobot <= 10) {
        return root->info.simbol;
    } else {
        if (root->right != NIL) return root->right->info.simbol;
        return 'H';
    }
}

bool bisaDimakan(int bobotPemain, int bobotTarget) {
    return bobotPemain >= bobotTarget;
}
