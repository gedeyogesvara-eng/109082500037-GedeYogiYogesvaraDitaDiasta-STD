#ifndef BSTREE_H
#define BSTREE_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left, right;
};

//soal 1
address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void InOrder(address root);

//soal 2
int hitungJumlahNode(address root);
int hitungNode(address root);
int hitungTotalInfo(address root, int start = 0);
int hitungTotal(address root);
int hitungKedalaman(address root, int start = 0);

//soal 3
void printPreorder(address root);
void printPostorder(address root);
void PreOrder(address root);
void PostOrder(address root);

#endif
