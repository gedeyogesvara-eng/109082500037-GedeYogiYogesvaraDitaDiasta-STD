# <h1 align="center">Laporan Praktikum Modul 13 - MULTI LINKED LIST</h1>
<p align="center">Gede Yogi Yogesvara Dita Diasta - 109082500037</p>

## Dasar Teori

### A. Pengertian Multi Linked List<br/>
Multi linked list adalah kumpulan beberapa list berbeda yang saling terhubung. Tiap elemen di dalamnya bisa membentuk list sendiri, jadi biasanya ada satu list induk dan list anak yang menempel di tiap elemen induk. Contoh di modul pakai list pegawai sebagai induk, dan tiap pegawai punya list anaknya masing-masing. Satu induk boleh punya banyak anak, tapi satu anak cuma punya satu induk.

### B. Struktur List Induk dan List Anak<br/>
#### 1. List Induk
List utama. Tiap elemennya menyimpan info induk, pointer next dan prev, serta satu list anak yang isinya pointer first dan last.
#### 2. List Anak
List yang ada di dalam tiap elemen induk. Elemen anak isinya info anak, next, dan prev, tapi pointernya cuma nyambung ke anak lain di induk yang sama. Jadi anak milik peg 1 tidak tercampur dengan anak milik peg 2.
#### 3. Representasi dengan Pointer
Di praktikum ini list induk dan list anak sama-sama pakai doubly linked list dengan pointer first dan last. Waktu elemen induk dialokasi, list anaknya langsung dibuat kosong (first dan last = Nil) supaya induk baru tidak membawa alamat anak yang acak.

### C. Operasi Insert pada Multi Linked List<br/>
#### 1. Insert Induk
Menurut modul, insert induk sama dengan insert biasa pada singly, doubly, dan circular linked list. Karena list induk di sini doubly, yang dipakai insertFirst, insertLast, dan insertAfter. Kalau Prec ternyata elemen terakhir, insertAfter hasilnya sama saja dengan insertLast.
#### 2. Insert Anak
Sebelum menambah anak, induknya harus ketemu dulu, biasanya dicari pakai findElm. Setelah itu anak baru dimasukkan ke list anak milik induk itu. Contoh di modul (Gambar 13-2 dan 13-3) anak baru untuk peg 1 ditaruh di posisi terakhir list anaknya.

### D. Operasi Delete pada Multi Linked List<br/>
#### 1. Delete Anak
Sama seperti insert anak, induknya dicari dulu. Setelah itu anaknya dihapus seperti delete di doubly linked list biasa, lalu elemen yang sudah lepas dari list didealokasi.
#### 2. Delete Induk
Kalau induk dihapus, semua anaknya harus ikut dihapus, seperti di Gambar 13-6 dan 13-7 waktu peg 1 dihapus. Kalau anaknya ditinggal, memorinya masih terpakai padahal sudah tidak ada pointer yang menunjuk ke sana (memory leak).

### E. Circular Linked List<br/>
Circular linked list adalah linked list yang elemen terakhirnya tidak menunjuk ke Nil tapi balik lagi ke elemen pertama (First). List kosong kalau First = Nil, dan kalau isinya cuma satu elemen, next elemen itu menunjuk ke dirinya sendiri. Karena ujung list tidak pernah Nil, penelusurannya biasanya pakai do-while yang berhenti waktu pointer bantu sudah balik ke First. Yang harus hati-hati ada di insertFirst dan insertLast, karena elemen terakhir harus dicari dulu supaya next-nya tetap ke First, lalu di deleteFirst dan deleteAfter, karena First harus dipindah kalau yang terhapus ternyata First.

## Guided

### 1. Multi Linked List Menu Restoran

#### mll.h
```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

#### mll.cpp
```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

#### main.cpp
```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
```

#### Output Guided 1 :

##### Output
![Output Guided 1 Bagian 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/guided1.png)

![Output Guided 1 Bagian 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/guided2.png)

![Output Guided 1 Bagian 3](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/guided3.png)

![Output Guided 1 Bagian 4](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/guided4.png)

![Output Guided 1 Bagian 5](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/guided5.png)

penjelasan singkat guided 1
Guided ini memakai multi linked list untuk menu restoran. List induknya berisi kategori makanan dan list anaknya berisi menu di tiap kategori, dua-duanya doubly linked list. Di main dibuat tiga kategori, Makanan Berat, Minuman, dan Dessert, lalu tiap kategori diisi menu, misalnya Makanan Berat isinya Nasi Goreng Spesial dan Ayam Bakar Madu. Setelah dites cari berdasarkan ID, datanya diupdate: Dessert diganti jadi Makanan Penutup, dan Nasi Goreng Spesial jadi Nasgor Gila dengan harga 28000. Terakhir Jus Alpukat dihapus pakai deleteFirstChild dan kategori terakhir dihapus pakai deleteLastParent. Puding Coklat ikut terhapus lewat hapusListAnak, jadi di tampilan akhir tinggal Makanan Berat dan Minuman.

## Unguided

### 1. Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut

#### multilist.h
```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL
#define boolean bool

typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeinduk info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);
void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);
void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);
void delAll(listinduk &L);

#endif
```

#### multilist.cpp
```C++
#include "multilist.h"
#include <iostream>

using namespace std;

boolean ListEmpty(listinduk L) {
    if (L.first == Nil) {
        return true;
    } else {
        return false;
    }
}

boolean ListEmptyAnak(listanak L) {
    if (L.first == Nil) {
        return true;
    } else {
        return false;
    }
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address nodeBaru = new elemen_list_induk;
    nodeBaru->info = P;
    nodeBaru->next = Nil;
    nodeBaru->prev = Nil;
    CreateListAnak(nodeBaru->lanak);
    return nodeBaru;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak nodeBaru = new elemen_list_anak;
    nodeBaru->info = P;
    nodeBaru->next = Nil;
    nodeBaru->prev = Nil;
    return nodeBaru;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q->info == X) {
            return Q;
        }
        Q = Q->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q->info == X) {
            return Q;
        }
        Q = Q->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (ListEmpty(L) == true || P == Nil || P == L.first) {
        return Nil;
    } else {
        address Q = L.first;
        while (Q != Nil) {
            if (Q->next == P) {
                return Q;
            }
            Q = Q->next;
        }
        return Nil;
    }
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (ListEmptyAnak(Lanak) == true || P == Nil || P == Lanak.first) {
        return Nil;
    } else {
        address_anak Q = Lanak.first;
        while (Q != Nil) {
            if (Q->next == P) {
                if (P->info == X) {
                    return Q;
                } else {
                    return Nil;
                }
            }
            Q = Q->next;
        }
        return Nil;
    }
}

void insertFirst(listinduk &L, address P) {
    if (ListEmpty(L) == true) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (Prec == Nil) {
        cout << "Prec tidak valid, induk " << P->info << " gagal ditambahkan!" << endl;
    } else if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (ListEmpty(L) == true) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L) == true) {
        L.first = P;
        L.last = P;
    } else {
        P->next = L.first;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (Prec == Nil) {
        cout << "Prec anak tidak valid, anak " << P->info << " gagal ditambahkan!" << endl;
    } else if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (ListEmptyAnak(L) == true) {
        L.first = P;
        L.last = P;
    } else {
        P->prev = L.last;
        L.last->next = P;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    P = Nil;
    if (ListEmpty(L) == true) {
        cout << "List induk kosong!" << endl;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delLast(listinduk &L, address &P) {
    P = Nil;
    if (ListEmpty(L) == true) {
        cout << "List induk kosong!" << endl;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (ListEmpty(L) == true) {
        cout << "List induk kosong!" << endl;
    } else if (Prec == Nil || Prec == L.last) {
        cout << "Tidak ada induk setelah Prec yang bisa dihapus!" << endl;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P == Nil) {
        cout << "Induk " << X << " tidak ditemukan, tidak ada yang dihapus!" << endl;
    } else {
        address Q = Nil;
        if (P == L.first) {
            delFirst(L, Q);
        } else if (P == L.last) {
            delLast(L, Q);
        } else {
            delAfter(L, Q, findBefore(L, P));
        }

        address_anak A = Nil;
        while (ListEmptyAnak(Q->lanak) == false) {
            delFirstAnak(Q->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(Q);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = Nil;
    if (ListEmptyAnak(L) == true) {
        cout << "List anak kosong!" << endl;
    } else {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = P->next;
            L.first->prev = Nil;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    P = Nil;
    if (ListEmptyAnak(L) == true) {
        cout << "List anak kosong!" << endl;
    } else {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = P->prev;
            L.last->next = Nil;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (ListEmptyAnak(L) == true) {
        cout << "List anak kosong!" << endl;
    } else if (Prec == Nil || Prec == L.last) {
        cout << "Tidak ada anak setelah Prec yang bisa dihapus!" << endl;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != Nil) {
            P->next->prev = Prec;
        } else {
            L.last = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P == Nil) {
        cout << "Anak " << X << " tidak ditemukan, tidak ada yang dihapus!" << endl;
    } else {
        address_anak Q = Nil;
        if (P == L.first) {
            delFirstAnak(L, Q);
        } else if (P == L.last) {
            delLastAnak(L, Q);
        } else {
            delAfterAnak(L, Q, findBeforeAnak(L, X, P));
        }
        dealokasiAnak(Q);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L) == true) {
        cout << "List induk kosong!" << endl;
    } else {
        address P = L.first;
        while (P != Nil) {
            cout << "Induk " << P->info << " -> anak : ";
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak) == true) {
        cout << "(tidak ada anak)" << endl;
    } else {
        address_anak P = Lanak.first;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address P = Nil;
    address_anak A = Nil;
    while (ListEmpty(L) == false) {
        delFirst(L, P);
        while (ListEmptyAnak(P->lanak) == false) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include "multilist.h"

using namespace std;

void hapusInduk(address &P) {
    if (P != Nil) {
        address_anak A = Nil;
        while (ListEmptyAnak(P->lanak) == false) {
            delFirstAnak(P->lanak, A);
            dealokasiAnak(A);
        }
        dealokasi(P);
        P = Nil;
    }
}

int main() {
    listinduk L;
    address P = Nil;
    address P1, P2, P3, P4, P5;
    address_anak A = Nil;
    address_anak B = Nil;

    cout << "=== 1. CREATE LIST ===" << endl;
    CreateList(L);
    if (ListEmpty(L) == true) {
        cout << "ListEmpty(L) : list induk kosong" << endl;
    } else {
        cout << "ListEmpty(L) : list induk tidak kosong" << endl;
    }
    cout << endl;

    cout << "=== 2. INSERT INDUK ===" << endl;
    P1 = alokasi(1);
    insertFirst(L, P1);
    cout << "insertFirst induk 1" << endl;

    P4 = alokasi(4);
    insertLast(L, P4);
    cout << "insertLast induk 4" << endl;

    P2 = alokasi(2);
    insertAfter(L, P2, P1);
    cout << "insertAfter induk 2 setelah induk 1" << endl;

    P3 = alokasi(3);
    insertAfter(L, P3, findElm(L, 2));
    cout << "insertAfter induk 3 setelah induk 2" << endl;

    P5 = alokasi(5);
    insertAfter(L, P5, L.last);
    cout << "insertAfter induk 5 setelah induk terakhir (4)" << endl;

    if (ListEmpty(L) == true) {
        cout << "ListEmpty(L) : list induk kosong" << endl;
    } else {
        cout << "ListEmpty(L) : list induk tidak kosong" << endl;
    }
    cout << endl;

    cout << "=== 3. INSERT ANAK ===" << endl;
    insertFirstAnak(P1->lanak, alokasiAnak(12));
    insertFirstAnak(P1->lanak, alokasiAnak(11));
    insertLastAnak(P1->lanak, alokasiAnak(14));
    insertAfterAnak(P1->lanak, alokasiAnak(13), findElm(P1->lanak, 12));
    cout << "Induk 1 diisi anak 11, 12, 13, 14" << endl;

    insertLastAnak(P2->lanak, alokasiAnak(21));
    insertLastAnak(P2->lanak, alokasiAnak(22));
    cout << "Induk 2 diisi anak 21, 22" << endl;

    insertFirstAnak(P4->lanak, alokasiAnak(41));
    insertAfterAnak(P4->lanak, alokasiAnak(42), findElm(P4->lanak, 41));
    insertLastAnak(P4->lanak, alokasiAnak(43));
    cout << "Induk 4 diisi anak 41, 42, 43" << endl;

    insertLastAnak(P5->lanak, alokasiAnak(52));
    insertFirstAnak(P5->lanak, alokasiAnak(51));
    cout << "Induk 5 diisi anak 51, 52" << endl;

    if (ListEmptyAnak(P3->lanak) == true) {
        cout << "ListEmptyAnak(induk 3) : list anak kosong" << endl;
    } else {
        cout << "ListEmptyAnak(induk 3) : list anak tidak kosong" << endl;
    }
    if (ListEmptyAnak(P1->lanak) == true) {
        cout << "ListEmptyAnak(induk 1) : list anak kosong" << endl;
    } else {
        cout << "ListEmptyAnak(induk 1) : list anak tidak kosong" << endl;
    }
    cout << endl;

    cout << "=== 4. PRINT MULTI LIST ===" << endl;
    printInfo(L);
    cout << "nbList(L) = " << nbList(L) << endl;
    P = L.first;
    while (P != Nil) {
        cout << "nbListAnak(induk " << P->info << ") = " << nbListAnak(P->lanak) << endl;
        P = P->next;
    }
    cout << "printInfoAnak(induk 4) : ";
    printInfoAnak(P4->lanak);
    cout << endl;

    cout << "=== 5. PENCARIAN ===" << endl;
    P = findElm(L, 3);
    if (P != Nil) {
        cout << "findElm(L, 3) : ditemukan induk " << P->info << endl;
    } else {
        cout << "findElm(L, 3) : tidak ditemukan" << endl;
    }
    P = findElm(L, 9);
    if (P != Nil) {
        cout << "findElm(L, 9) : ditemukan induk " << P->info << endl;
    } else {
        cout << "findElm(L, 9) : tidak ditemukan" << endl;
    }

    A = findElm(P1->lanak, 13);
    if (A != Nil) {
        cout << "findElm(anak induk 1, 13) : ditemukan anak " << A->info << endl;
    } else {
        cout << "findElm(anak induk 1, 13) : tidak ditemukan" << endl;
    }
    A = findElm(P1->lanak, 99);
    if (A != Nil) {
        cout << "findElm(anak induk 1, 99) : ditemukan anak " << A->info << endl;
    } else {
        cout << "findElm(anak induk 1, 99) : tidak ditemukan" << endl;
    }

    if (fFindElm(L, P3) == true) {
        cout << "fFindElm(L, P3) : true, alamat induk 3 ada di list" << endl;
    } else {
        cout << "fFindElm(L, P3) : false" << endl;
    }
    address Pluar = alokasi(100);
    if (fFindElm(L, Pluar) == true) {
        cout << "fFindElm(L, Pluar) : true" << endl;
    } else {
        cout << "fFindElm(L, Pluar) : false, induk 100 tidak ada di list" << endl;
    }
    dealokasi(Pluar);

    A = findElm(P1->lanak, 13);
    if (fFindElmanak(P1->lanak, A) == true) {
        cout << "fFindElmanak(anak induk 1, anak 13) : true" << endl;
    } else {
        cout << "fFindElmanak(anak induk 1, anak 13) : false" << endl;
    }
    if (fFindElmanak(P2->lanak, A) == true) {
        cout << "fFindElmanak(anak induk 2, anak 13) : true" << endl;
    } else {
        cout << "fFindElmanak(anak induk 2, anak 13) : false, anak 13 bukan milik induk 2" << endl;
    }

    P = findBefore(L, P3);
    if (P != Nil) {
        cout << "findBefore(L, induk 3) : induk " << P->info << endl;
    } else {
        cout << "findBefore(L, induk 3) : Nil" << endl;
    }
    P = findBefore(L, L.first);
    if (P != Nil) {
        cout << "findBefore(L, induk 1) : induk " << P->info << endl;
    } else {
        cout << "findBefore(L, induk 1) : Nil, karena induk 1 elemen pertama" << endl;
    }

    A = findElm(P1->lanak, 13);
    B = findBeforeAnak(P1->lanak, 13, A);
    if (B != Nil) {
        cout << "findBeforeAnak(anak induk 1, 13, anak 13) : anak " << B->info << endl;
    } else {
        cout << "findBeforeAnak(anak induk 1, 13, anak 13) : Nil" << endl;
    }
    B = findBeforeAnak(P1->lanak, 99, A);
    if (B != Nil) {
        cout << "findBeforeAnak(anak induk 1, 99, anak 13) : anak " << B->info << endl;
    } else {
        cout << "findBeforeAnak(anak induk 1, 99, anak 13) : Nil, info tidak cocok" << endl;
    }
    B = findBeforeAnak(P1->lanak, 11, P1->lanak.first);
    if (B != Nil) {
        cout << "findBeforeAnak(anak induk 1, 11, anak 11) : anak " << B->info << endl;
    } else {
        cout << "findBeforeAnak(anak induk 1, 11, anak 11) : Nil, karena anak 11 elemen pertama" << endl;
    }
    cout << endl;

    cout << "=== 6. DELETE ANAK ===" << endl;
    delFirstAnak(P1->lanak, A);
    if (A != Nil) {
        cout << "delFirstAnak induk 1 -> anak " << A->info << " dihapus" << endl;
        dealokasiAnak(A);
    }
    delLastAnak(P1->lanak, A);
    if (A != Nil) {
        cout << "delLastAnak induk 1 -> anak " << A->info << " dihapus" << endl;
        dealokasiAnak(A);
    }
    delAfterAnak(P1->lanak, A, findElm(P1->lanak, 12));
    if (A != Nil) {
        cout << "delAfterAnak induk 1 setelah anak 12 -> anak " << A->info << " dihapus" << endl;
        dealokasiAnak(A);
    }
    delPAnak(P4->lanak, 42);
    cout << "delPAnak induk 4 -> anak 42 dihapus" << endl;
    cout << "delPAnak induk 4 dengan anak 99 : ";
    delPAnak(P4->lanak, 99);
    cout << "delFirstAnak induk 3 : ";
    delFirstAnak(P3->lanak, A);
    cout << endl;
    printInfo(L);
    cout << endl;

    cout << "=== 7. DELETE INDUK ===" << endl;
    delP(L, 4);
    cout << "delP(L, 4) -> induk 4 (posisi di tengah) dihapus beserta anak-anaknya" << endl;
    cout << "delP(L, 9) : ";
    delP(L, 9);
    delFirst(L, P);
    if (P != Nil) {
        cout << "delFirst -> induk " << P->info << " dihapus beserta " << nbListAnak(P->lanak) << " anaknya" << endl;
        hapusInduk(P);
    }
    delLast(L, P);
    if (P != Nil) {
        cout << "delLast -> induk " << P->info << " dihapus beserta " << nbListAnak(P->lanak) << " anaknya" << endl;
        hapusInduk(P);
    }
    delAfter(L, P, findElm(L, 2));
    if (P != Nil) {
        cout << "delAfter setelah induk 2 -> induk " << P->info << " dihapus beserta " << nbListAnak(P->lanak) << " anaknya" << endl;
        hapusInduk(P);
    }
    cout << "delAfter setelah induk terakhir : ";
    delAfter(L, P, L.last);
    cout << endl;
    printInfo(L);
    cout << "nbList(L) = " << nbList(L) << endl;
    cout << endl;

    cout << "=== 8. DELETE ALL ===" << endl;
    delAll(L);
    printInfo(L);
    cout << "nbList(L) = " << nbList(L) << endl;
    if (ListEmpty(L) == true) {
        cout << "ListEmpty(L) : list induk kosong" << endl;
    } else {
        cout << "ListEmpty(L) : list induk tidak kosong" << endl;
    }

    return 0;
}
```

#### Output Unguided 1 :

##### Output
![Output Unguided 1 Bagian 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/soal1.png)

![Output Unguided 1 Bagian 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/soal1.2.png)

![Output Unguided 1 Bagian 3](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/soal1.3.png)

penjelasan unguided 1
Header multilist.h dari modul tidak bisa langsung dicompile, jadi ada yang saya ubah. Info di elemen_list_induk saya ganti jadi infotypeinduk, parameter list di printInfo dan nbList saya ganti jadi listinduk, dan saya tambah #define boolean bool karena tipe boolean tidak dikenal di C++. Induk dan anak sama-sama doubly linked list berisi integer, dan di alokasi list anak dari induk baru langsung dikosongkan pakai CreateListAnak.

delFirst, delLast, dan delAfter (induk maupun anak) cuma melepas elemen dari list dan mengembalikannya lewat P, belum didealokasi, sesuai F.S. di header modul. Yang langsung dealokasi itu delP, delPAnak, dan delAll. Khusus delP dan delAll, semua anaknya dihapus dulu baru induknya. findBeforeAnak hanya mengembalikan elemen sebelum P kalau P memang ada di list anak dan info P sama dengan X.

Di main dibuat induk 1 sampai 5, dan induk 3 sengaja tidak diberi anak. Untuk delete anak, anak 11, 14, dan 13 milik induk 1 dihapus pakai delFirstAnak, delLastAnak, dan delAfterAnak, lalu anak 42 dihapus pakai delPAnak. Untuk delete induk, delP(L, 4) menghapus induk 4 yang posisinya di tengah, lalu delFirst, delLast, dan delAfter menghapus induk 1, 5, dan 3. Sisanya tinggal induk 2 dengan anak 21 dan 22, dan setelah delAll list induk kosong dengan nbList 0.

### 2. Buatlah ADT circular linked list dengan info data mahasiswa di file circularlist.h, implementasinya di circularlist.cpp, lalu coba pada main.cpp

#### circularlist.h
```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#define CreateList createList
#endif
```

#### circularlist.cpp
```C++
#include "circularlist.h"
#include <iostream>

using namespace std;

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P->next = L.First;
        last->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil) {
        cout << "List kosong atau Prec tidak valid!" << endl;
    } else {
        P->next = Prec->next;
        Prec->next = P;
    }
}

void insertLast(List &L, address P) {
    if (L.First == Nil) {
        L.First = P;
        P->next = P;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        last->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) {
        cout << "List kosong!" << endl;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address last = L.First;
        while (last->next != L.First) {
            last = last->next;
        }
        P = L.First;
        L.First = P->next;
        last->next = L.First;
        P->next = Nil;
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.First == Nil || Prec == Nil) {
        cout << "List kosong atau Prec tidak valid!" << endl;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P == L.First) {
            L.First = P->next;
        }
        P->next = Nil;
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First == Nil) {
        cout << "List kosong!" << endl;
    } else if (L.First->next == L.First) {
        P = L.First;
        L.First = Nil;
        P->next = Nil;
    } else {
        address Q = L.First;
        while (Q->next->next != L.First) {
            Q = Q->next;
        }
        P = Q->next;
        Q->next = L.First;
        P->next = Nil;
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    } else {
        address P = L.First;
        do {
            if (P->info.nim == x.nim) {
                return P;
            }
            P = P->next;
        } while (P != L.First);
        return Nil;
    }
}

void printInfo(List L) {
    if (L.First == Nil) {
        cout << "List kosong!" << endl;
    } else {
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

#### main.cpp
```C++
#include <iostream>
#include <string>
#include "circularlist.h"

using namespace std;

address createData(string nama, string nim, char jenis_kelamin, float ipk) {
    /**
     * PR : mengalokasikan sebuah elemen list dengan info sesuai input
     * FS : address P menunjuk elemen dengan info sesuai input
     */
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main() {
    List L;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout << "coba insert first, last, dan after" << endl;

    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L, P1);

    P1 = createData("Fahmi", "06", 'l', 3.45);
    insertLast(L, P1);

    P1 = createData("Bobi", "02", 'l', 3.71);
    insertFirst(L, P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L, P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L, P1);

    x.nim = "07";
    P1 = findElm(L, x);
    P2 = createData("Hilmi", "08", 'l', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L, x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L, x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);

    printInfo(L);
    return 0;
}
```

#### Output Unguided 2 :

##### Output
![Output Unguided 2 Bagian 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/soal2.png)

![Output Unguided 2 Bagian 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-13/img/soal2.2.png)

penjelasan unguided 2
ADT di soal cuma punya First dan pointer next, jadi yang saya buat singly circular linked list, walaupun di modul tertulis implementasi ADT Doubly Linked list. Infonya struct mahasiswa berisi nama, nim, jenis kelamin, dan ipk. Karena tidak ada pointer last, insertFirst dan insertLast harus cari elemen terakhir dulu pakai while sampai next-nya First. Kalau list masih kosong, elemen baru menunjuk ke dirinya sendiri. Di deleteFirst, deleteLast, dan deleteAfter, list kosong dan list yang isinya cuma satu dicek dulu, dan deleteAfter memindahkan First kalau Prec-nya elemen terakhir. findElm dan printInfo pakai do-while yang berhenti waktu pointernya balik ke First.

main.cpp-nya tidak sama persis dengan Gambar 13-10. Kalau kode itu diketik apa adanya, Hilmi muncul setelah Bobi dan Cindi malah ada di urutan terakhir, padahal output di Gambar 13-11 urut dari Ali sampai Hilmi. Jadi urutan insertAfter untuk Cindi dan Hilmi saya tukar, dan jenis kelamin Hilmi saya ganti jadi l seperti di gambar output. Hasilnya sama dengan Gambar 13-11.

## Kesimpulan
Dari praktikum modul 13 ini saya jadi paham kalau di multi linked list anak selalu diakses lewat induknya. Induk harus dicari dulu sebelum menambah atau menghapus anak, dan waktu induk dihapus semua anaknya harus didealokasi dulu supaya memorinya tidak tertinggal. Di circular linked list, karena ujungnya tidak pernah Nil, perulangannya harus berhenti waktu pointer balik ke First, dan kasus list kosong, list isi satu elemen, dan elemen First yang terhapus harus ditangani sendiri. Ada juga bagian kode di modul yang harus saya sesuaikan dulu, yaitu header multilist.h supaya bisa dicompile dan main.cpp soal kedua supaya hasilnya sama dengan Gambar 13-11.

## Referensi
[1] Fakultas Informatika. (2026). Modul 13 Multi Linked List. Telkom University.
