# <h1 align="center">Laporan Praktikum Modul 10 - TREE (BAGIAN PERTAMA)</h1>
<p align="center">Gede Yogi Yogesvara Dita Diasta - 109082500037</p>

## Dasar Teori

### A. Rekursif<br/>
Rekursif adalah proses ketika sebuah fungsi atau prosedur memanggil dirinya sendiri untuk menyelesaikan suatu masalah dengan cara memecahnya menjadi submasalah yang lebih kecil. Agar proses rekursif bisa berhenti dan tidak berjalan terus tanpa batas, fungsi rekursif harus memenuhi dua kriteria utama:

#### 1. Base Case
Kondisi batas yang menghentikan pemanggilan rekursif dan langsung mengembalikan nilai akhir tanpa memanggil dirinya kembali.
#### 2. Recursive Case
Bagian fungsi yang memanggil dirinya sendiri dengan nilai parameter yang terus bergerak mendekati kondisi base case.

Kelebihan rekursif adalah penulisan kode menjadi jauh lebih ringkas dan mudah dipahami terutama saat mengelola struktur data bercabang seperti tree. Kekurangannya adalah pemakaian memori call stack yang cukup besar setiap kali fungsi dipanggil sehingga bisa menyebabkan stack overflow jika pemanggilannya terlalu dalam, serta waktu eksekusi terkadang lebih lambat dibanding perulangan biasa karena adanya pemanggilan fungsi berulang.

### B. Pengertian dan Terminologi Tree<br/>
Tree adalah struktur data non-linear yang menggambarkan hubungan bertingkat atau hierarkis (one-to-many) antar elemen. Elemen di dalam tree saling terhubung melalui cabang tanpa membentuk siklus tertutup. Beberapa istilah dasar pada struktur data tree yaitu:

#### 1. Node
Elemen atau simpul pada tree yang menyimpan data atau info beserta pointer penunjuk ke node anaknya.
#### 2. Root
Node paling atas pada tree yang menjadi titik awal dan tidak memiliki parent.
#### 3. Parent dan Child
Node pendahulu tepat di atas suatu node disebut parent, sedangkan node tepat di bawahnya disebut child.
#### 4. Sibling
Node-node yang berada pada tingkat yang sama dan memiliki parent yang sama.
#### 5. Leaf dan Internal Node
Leaf adalah node paling ujung yang tidak memiliki child sama sekali (left == Nil dan right == Nil), sedangkan internal node adalah node yang memiliki minimal satu child.
#### 6. Subtree
Bagian dari tree yang terdiri dari suatu node beserta seluruh node keturunan di bawahnya.
#### 7. Degree
Banyaknya child yang dimiliki oleh suatu node.
#### 8. Level, Depth, dan Height
Level menunjukkan posisi tingkatan suatu node yang dihitung mulai dari root, sedangkan depth (kedalaman) atau height (tinggi) menunjukkan jumlah level maksimum atau jalur terpanjang dari root sampai ke leaf terjauh.

### C. Jenis-Jenis Tree<br/>
#### 1. Ordered Tree
Tree yang memperhatikan urutan posisi anak pada setiap nodenya, sehingga susunan anak dari kiri ke kanan memiliki arti yang berbeda jika urutannya ditukar.
#### 2. Binary Tree
Tree yang setiap nodenya paling banyak hanya boleh memiliki dua child, yaitu child kiri (left) dan child kanan (right).
#### 3. Complete Binary Tree
Binary tree yang seluruh levelnya terisi penuh oleh node, kecuali mungkin pada level paling bawah yang terisi rapat mulai dari sebelah kiri.
#### 4. Extended Binary Tree
Binary tree yang menambahkan simpul eksternal khusus pada setiap pointer atau cabang yang kosong sehingga setiap node internal memiliki tepat dua anak, sedangkan jika seluruh cabangnya miring ke satu arah saja disebut skewed binary tree.
#### 5. Binary Search Tree (BST)
Binary tree terurut dengan aturan semua nilai pada subtree kiri lebih kecil dari parent (left < root), sedangkan semua nilai pada subtree kanan lebih besar dari parent (right > root).
#### 6. AVL Tree
Pengembangan dari Binary Search Tree yang dapat menyeimbangkan dirinya sendiri secara otomatis dengan menjaga selisih tinggi antara subtree kiri dan subtree kanan maksimal bernilai 1.
#### 7. Heap Tree
Complete binary tree yang memenuhi aturan keterurutan tumpukan, baik berupa max-heap di mana nilai parent selalu lebih besar atau sama dengan child, maupun min-heap di mana nilai parent selalu lebih kecil atau sama dengan child.

### D. Operasi Dasar pada Binary Search Tree<br/>
#### 1. Insert
Operasi menyisipkan node baru ke dalam BST dimulai dari root. Jika nilai data baru lebih kecil dari node saat ini maka penelusuran bergerak ke cabang kiri, dan jika lebih besar bergerak ke cabang kanan sampai menemukan posisi kosong (Nil) untuk menaruh node baru tersebut.
#### 2. Search
Operasi mencari nilai tertentu mulai dari root dengan menelusuri cabang kiri jika nilai yang dicari lebih kecil atau cabang kanan jika lebih besar, sehingga pencarian lebih terarah dan tidak perlu memeriksa seluruh node satu per satu.
#### 3. Update
Operasi mengubah nilai data pada suatu node di dalam tree. Pada BST pengubahan nilai harus tetap menjaga aturan keterurutan kiri lebih kecil dan kanan lebih besar, sehingga biasanya dilakukan dengan menghapus nilai lama terlebih dahulu lalu melakukan insert nilai yang baru.
#### 4. Delete
Operasi menghapus node tertentu dari BST yang terbagi menjadi empat kondisi: (1) jika node yang dihapus merupakan leaf maka node tersebut langsung dihapus dan pointernya diubah menjadi Nil, (2) jika node yang dihapus hanya punya child kanan maka posisinya langsung digantikan oleh child kanannya, (3) jika node yang dihapus hanya punya child kiri maka posisinya langsung digantikan oleh child kirinya, dan (4) jika node yang dihapus punya dua child maka nilai pada node tersebut digantikan oleh nilai most-left dari subtree kanan (node successor), kemudian node successor pada subtree kanan tersebut dihapus.
#### 5. Most-Left dan Most-Right
Most-left adalah penelusuran mengikuti pointer left terus-menerus sampai ujung paling kiri untuk mendapatkan nilai terkecil pada BST, sedangkan most-right mengikuti pointer right terus-menerus sampai ujung paling kanan untuk mendapatkan nilai terbesar.

### E. Penelusuran (Traversal) pada Binary Tree<br/>
#### 1. Pre-Order
Penelusuran dengan urutan mengunjungi root terlebih dahulu, lalu menelusuri subtree kiri, kemudian menelusuri subtree kanan.
#### 2. In-Order
Penelusuran dengan urutan menelusuri subtree kiri terlebih dahulu, lalu mengunjungi root, kemudian menelusuri subtree kanan. Pada BST penelusuran in-order selalu menghasilkan urutan nilai dari yang paling kecil sampai paling besar.
#### 3. Post-Order
Penelusuran dengan urutan menelusuri subtree kiri terlebih dahulu, lalu menelusuri subtree kanan, dan terakhir mengunjungi root. Urutan ini juga biasa dipakai saat menghapus seluruh node pada tree mulai dari bawah sampai ke root.

## Guided

### 1. Fungsi Rekursif Menghitung Pangkat 2

#### rekursif.h
```C++
#ifndef REKURSIF_H
#define REKURSIF_H

int pangkat_2(int x);

#endif
```

#### rekursif.cpp
```C++
#include "rekursif.h"

int pangkat_2(int x) {
    if (x == 0) {
        return 1; // Base case: any number to the power of 0 is 1
    } else {
        return 2 * pangkat_2(x - 1); // Recursive case: multiply by 2 and call the function with x-1
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main() {
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0) {
        cout << "Nilai x harus lebih besar atau sama dengan 0." << endl;
    } else {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```

#### Output Guided 1 :

##### Output
![Output Guided 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-10/img/guided1.png)

penjelasan singkat guided 1
Program ini menerapkan fungsi rekursif untuk menghitung nilai 2 pangkat x (2^x). Pada file rekursif.cpp, fungsi pangkat_2 menggunakan kondisi x == 0 sebagai base case yang mengembalikan nilai 1 karena bilangan berapa pun jika dipangkatkan 0 hasilnya 1. Kalau x lebih besar dari 0, fungsi masuk ke bagian recursive case dengan mengalikan 2 terhadap hasil pemanggilan pangkat_2(x - 1) secara berulang sampai nilai x turun mencapai 0. Di main.cpp, program meminta input x dari user lalu mengecek terlebih dahulu supaya nilai x tidak negatif sebelum menampilkan hasil perhitungannya.

### 2. Binary Search Tree (BST)

#### bst.h
```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST
{
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);
#endif
```

#### bst.cpp
```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

#### main.cpp
```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

#### Output Guided 2 :

##### Output
![Output Guided 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-10/img/guided2.png)

penjelasan singkat guided 2
Program ini mengimplementasikan ADT Binary Search Tree berbasis menu interaktif menggunakan struct BST yang menyimpan angka serta pointer left dan right. Prosedur insertNode menyisipkan node baru secara rekursif ke cabang kiri jika nilainya lebih kecil dan ke cabang kanan jika lebih besar. Prosedur searchByData mencari angka memakai perulangan while sekaligus menampilkan parent, sibling, serta child kiri dan kanan dari node yang ditemukan. Selain itu tersedia penelusuran preOrder, inOrder, dan postOrder, perhitungan jumlah node pada fungsi size dan tinggi level pada fungsi height, pencarian nilai paling ujung dengan mostLeft dan mostRight, serta penghapusan node pada deleteNode yang menangani empat kondisi termasuk mengambil mostLeft dari subtree kanan sebagai pengganti saat node yang dihapus memiliki dua child.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked List sebagai berikut di dalam file "bstree.h" dan implementasikan pada file "bstree.cpp"

#### bstree.h
```C++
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

#endif
```

#### bstree.cpp
```C++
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
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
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
    cout << endl;
    return 0;
}
```

#### Output Unguided 1 :

##### Output
![Output Unguided 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-10/img/soal1.png)

penjelasan unguided 1
Program ini mengimplementasikan ADT Binary Search Tree menggunakan representasi pointer dengan struct Node yang berisi info bertipe integer serta pointer left dan right. Fungsi alokasi membuat node baru di memori dengan left dan right diatur ke Nil. Prosedur insertNode menyisipkan nilai x secara rekursif ke cabang kiri jika lebih kecil dari info pada node saat ini dan ke cabang kanan jika lebih besar, sedangkan jika nilainya sama maka diabaikan sehingga angka 6 yang dimasukkan dua kali tetap hanya masuk satu kali ke dalam tree. Fungsi findNode mencari alamat node menggunakan perulangan while dengan pointer nodeBantu yang bergerak ke kiri atau ke kanan sesuai perbandingan nilai sampai ditemukan atau mencapai Nil. Saat diuji dengan urutan input 1, 2, 6, 4, 5, 3, 6, 7 lalu ditampilkan dengan InOrder, hasilnya tercetak terurut menaik yaitu 1 - 2 - 3 - 4 - 5 - 6 - 7 -.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut : hitungJumlahNode, hitungTotalInfo, dan hitungKedalaman

#### bstree.h
```C++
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

#endif
```

#### bstree.cpp
```C++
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
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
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
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah node: " << hitungNode(root) << endl;
    cout << "total: " << hitungTotal(root) << endl;
    return 0;
}
```

#### Output Unguided 2 :

##### Output
![Output Unguided 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-10/img/soal2.png)

penjelasan unguided 2
Pada soal kedua ditambahkan tiga fungsi rekursif untuk menghitung jumlah node, total nilai info, dan kedalaman maksimum dari BST. Fungsi hitungJumlahNode (beserta wrapper hitungNode) menjumlahkan 1 untuk node saat ini ditambah hasil pemanggilan rekursif ke cabang kiri dan kanan sampai bertemu Nil, sehingga diperoleh jumlah node sebanyak 7. Fungsi hitungTotalInfo (beserta wrapper hitungTotal) menjumlahkan seluruh nilai info dari tiap node yaitu 1 + 2 + 3 + 4 + 5 + 6 + 7 sehingga menghasilkan total 28, dengan kondisi dasar mengembalikan nilai start ketika root bernilai Nil. Fungsi hitungKedalaman meneruskan nilai start + 1 setiap turun satu level ke cabang kiri maupun kanan lalu membandingkan hasil keduanya untuk mengambil nilai paling besar, sehingga dari jalur terpanjang 1 -> 2 -> 6 -> 4 -> 3 (atau 5) diperoleh kedalaman 5.

### 3. Print tree secara pre-order dan post-order

#### bstree.h
```C++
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
```

#### bstree.cpp
```C++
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
```

#### main.cpp
```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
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
    cout << endl;

    cout << "PostOrder : ";
    printPostorder(root3);
    cout << endl;

    return 0;
}
```

#### Output Unguided 3 :

##### Output
![Output Unguided 3](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-10/img/soal3.png)

penjelasan unguided 3
Pada soal ketiga ditambahkan prosedur printPreorder dan printPostorder untuk mencetak isi tree sesuai ilustrasi Gambar 10-18 pada modul. Tree root3 dibentuk dengan urutan insert 6, 4, 7, 2, 5, 1, 3 sehingga angka 6 menjadi root, cabang kirinya berisi 4 yang bercabang lagi ke kiri 2 (memiliki anak 1 dan 3) serta ke kanan 5, sedangkan cabang kanan dari root berisi 7. Pada printPreorder pencetakan dilakukan mulai dari root lebih dulu baru cabang kiri lalu cabang kanan sehingga menghasilkan urutan 6 - 4 - 2 - 1 - 3 - 5 - 7 -. Sebaliknya pada printPostorder pencetakan mendahulukan cabang kiri lalu cabang kanan dan terakhir root, sehingga leaf paling bawah tercetak lebih awal dan root 6 tercetak paling akhir menjadi 1 - 3 - 2 - 5 - 4 - 7 - 6 -.

## Kesimpulan
Dari praktikum modul 10 ini saya belajar bagaimana menerapkan konsep rekursif dan struktur data Binary Search Tree (BST) menggunakan representasi pointer. Saya jadi lebih paham bahwa aturan pada BST yang menempatkan nilai lebih kecil di cabang kiri dan nilai lebih besar di cabang kanan membuat proses insert maupun pencarian data menjadi jauh lebih terarah. Selain itu saya juga memahami cara kerja fungsi rekursif dengan base case root == Nil untuk menghitung jumlah node, total nilai info, dan kedalaman tree, serta perbedaan urutan pembacaan data antara penelusuran pre-order, in-order yang selalu menghasilkan data terurut menaik, dan post-order yang membaca dari leaf paling bawah menuju root.

## Referensi
[1] Fakultas Informatika. (2026). Modul 10 Tree (Bagian Pertama). Telkom University.
