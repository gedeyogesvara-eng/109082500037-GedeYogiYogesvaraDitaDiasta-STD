#include "bstree.h"
#include <iostream>

using namespace std;

address alokasi(infotype x) {
    address nodeBaru = new Node;
    nodeBaru->info = x;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
        return;
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    address nodeBantu = root;
    while (nodeBantu != Nil) {
        if (x < nodeBantu->info) {
            nodeBantu = nodeBantu->left;
        } else if (x > nodeBantu->info) {
            nodeBantu = nodeBantu->right;
        } else if (x == nodeBantu->info) {
            return nodeBantu;
        }
    }
    return Nil;
}

void printInorder(address root) {
    if (root == Nil) {
        return;
    }
    printInorder(root->left);
    cout << root->info << " - ";
    printInorder(root->right);
}

void InOrder(address root) {
    printInorder(root);
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungNode(address root) {
    return hitungJumlahNode(root);
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        return start + root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
    }
}

int hitungTotal(address root) {
    return hitungTotalInfo(root, 0);
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}

void printPreorder(address root) {
    if (root == Nil) {
        return;
    }
    cout << root->info << " - ";
    printPreorder(root->left);
    printPreorder(root->right);
}

void printPostorder(address root) {
    if (root == Nil) {
        return;
    }
    printPostorder(root->left);
    printPostorder(root->right);
    cout << root->info << " - ";
}

void PreOrder(address root) {
    printPreorder(root);
}

void PostOrder(address root) {
    printPostorder(root);
}