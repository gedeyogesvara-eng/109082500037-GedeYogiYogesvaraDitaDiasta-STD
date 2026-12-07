#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    //soal 1
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);

    InOrder(root);
    cout << "\n";

    //soal 2
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node: " << hitungNode(root) << endl;
    cout << "total: " << hitungTotal(root) << endl;

    //soal 3
        address root3 = Nil;
    insertNode(root3, 6);
    insertNode(root3, 4);
    insertNode(root3, 7);
    insertNode(root3, 2);
    insertNode(root3, 5);
    insertNode(root3, 1);
    insertNode(root3, 3);

    cout << "PreOrder  : ";
    printPreorder(root3);
    cout << "\n";
    cout << "PostOrder : ";
    printPostorder(root3);
    cout << endl;

    return 0;
}