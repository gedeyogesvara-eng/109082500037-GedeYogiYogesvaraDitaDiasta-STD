# <h1 align="center">Laporan Praktikum Modul 8 - QUEUE</h1>
<p align="center">Gede Yogi Yogesvara Dita Diasta - 109082500037</p>

## Dasar Teori

### A. Queue<br/>
Queue adalah struktur data yang diumpamakan seperti sebuah antrean, misalnya antrean pada loket pembelian tiket kereta api. Prinsip dasarnya adalah FIFO (First In First Out), yaitu elemen yang pertama kali masuk akan menjadi elemen yang pertama kali dilayani atau diakses, dan elemen yang terakhir masuk akan dilayani paling akhir. Queue dapat diimplementasikan menggunakan array (representasi tabel) maupun linked list (representasi pointer).

Pada queue terdapat dua penanda posisi, yaitu head sebagai elemen paling depan dan tail sebagai elemen paling belakang. Queue dinyatakan kosong jika head bernilai Nil (pada pointer) atau bernilai -1 (pada tabel).

### B. Operasi Dasar Queue<br/>
#### 1. Insert / Enqueue
Operasi penyisipan elemen yang selalu dilakukan pada bagian akhir queue (tail). Pada linked list, elemen baru dikaitkan ke `Q.tail->next` lalu tail dipindahkan ke elemen baru tersebut.
#### 2. Delete / Dequeue
Operasi pengambilan elemen yang selalu dilakukan pada bagian awal queue (head). Pada linked list, head dipindahkan ke elemen `next` dari head yang lama, lalu elemen yang lama dilepas dari queue.

### C. Queue Representasi Pointer<br/>
Queue dengan representasi pointer menggunakan linked list sehingga jumlah elemennya tidak terbatas dan memerlukan manajemen memori (alokasi dan dealokasi). Primitif-primitifnya antara lain isEmpty, CreateQueue, alokasi, dealokasi, findElm, fFindElm, insert, deleteQueue, printInfo, nbList, dan delAll.

### D. Queue Representasi Tabel (Array)<br/>
Queue dengan representasi tabel memiliki jumlah elemen yang terbatas dan tidak memerlukan manajemen memori. Terdapat tiga alternatif mekanisme:

#### 1. Alternatif 1 (Head Diam, Tail Bergerak)
Head selalu berada di indeks awal selama queue tidak kosong, hanya tail yang bergerak maju ketika ada penambahan elemen. Saat penghapusan, semua elemen digeser satu posisi ke depan lalu tail mundur. Cara ini mirip dengan orang yang maju saat mengantre, tetapi kurang efisien karena ada proses pergeseran.
#### 2. Alternatif 2 (Head Bergerak, Tail Bergerak)
Head dan tail sama-sama bergerak maju. Saat penghapusan, head cukup maju satu posisi tanpa menggeser elemen sehingga lebih efisien. Kekurangannya, dapat terjadi kondisi queue penuh semu, yaitu tail sudah mencapai indeks maksimal padahal masih ada ruang kosong di depan head.
#### 3. Alternatif 3 (Head dan Tail Berputar / Circular)
Head dan tail berputar mengelilingi indeks tabel, sehingga ketika mencapai indeks maksimal posisi berikutnya kembali ke indeks awal. Tidak diperlukan pergeseran elemen dan ruang kosong di depan head dapat dimanfaatkan kembali. Strategi ini sering disebut circular buffer.

## Guided

### 1. Queue Representasi Pointer (Linked List)

#### `queue.h`
```C++
/*file: queue.h
contoh ADT queue dengan representasi fisik pointer
representasi address dengan pointer
info tipe adalah integer */

#ifndef QUEUE_H_INCLUDE
#define QUEUE_H_INCLUDE

#include <iostream>
using namespace std;

#define Nil NULL
#define boolean bool

typedef int infotype;
typedef struct elmQ *address;

struct elmQ {
    infotype info;
    address next;
};

/* deklarasi tipe data queue, terdiri dari head dan tail, queue kosong jika
   head == Nil */
struct queue {
    address head, tail;
};

/*prototype*/
/********* pengecekan apakah queue kosong ***********/
boolean isEmpty (queue Q);
/*mengembalikan nilai true jika queue kosong*/

/********* pembuatan queue kosong *********/
void CreateQueue (queue &Q);
/* I.S. sembarang
   F.S. terbentuk queue kosong*/

/********* manajemen memori *********/
address alokasi (infotype X);
/* mengirimkan address dari alokasi elemen
   jika alokasi berhasil, maka nilai address tidak Nil dan jika gagal, nilai
   address Nil */

void dealokasi (address P);
/* I.S. P terdefinisi
   F.S. memori yang digunakan P dikembalikan ke sistem */

/********* pencarian sebuah elemen list *********/
address findElm (queue Q, infotype X);
/* mencari apakah ada elemen queue dengan P->info = X
   jika ada, mengembalikan address elemen tsb, dan Nil jika sebaliknya */

boolean fFindElm (queue Q, address P);
/* mencari apakah ada elemen queue dengan alamat P
   mengembalikan true jika ada dan false jika tidak ada */

/********* penambahan elemen **********/
void insert (queue &Q, address P);
/* I.S. sembarang, P sudah dialokasikan
   F.S. menempatkan elemen beralamat P pada akhir queue*/

/********* penghapusan sebuah elemen **********/
void deleteQueue (queue &Q, address &P);
/* I.S. queue tidak kosong
   F.S. menunjuk elemen pertama queue, head dari queue menunjuk pada next
   elemen head yang lama. Queue mungkin menjadi kosong */

/********* proses semua elemen queue**********/
void printInfo (queue Q);
/* I.S. queue mungkin tidak kosong
   F.S. jika queue tidak kosong, maka menampilkan semua info yang ada pada
   queue */

int nbList (queue Q);
/* mengembalikan jumlah elemen pada queue */

void delAll (queue &Q);
/* menghapus semua elemen pada queue dan semua elemen di-dealokasi */

#endif
```

#### `queue.cpp`
```C++
#include "queue.h"

boolean isEmpty(queue Q) {
    return (Q.head == Nil);
}

void CreateQueue(queue &Q) {
    Q.head = Nil;
    Q.tail = Nil;
}

address alokasi(infotype X) {
    address P = new (nothrow) elmQ;
    if (P != Nil) {
        P->info = X;
        P->next = Nil;
    }
    return P;
}

void dealokasi(address P) {
    delete P;
}

address findElm(queue Q, infotype X) {
    address P = Q.head;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(queue Q, address P) {
    address R = Q.head;
    while (R != Nil) {
        if (R == P) {
            return true;
        }
        R = R->next;
    }
    return false;
}

void insert(queue &Q, address P) {
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        (Q.tail)->next = P;
        Q.tail = P;
    }
}

void deleteQueue(queue &Q, address &P) {
    P = Q.head;
    if (Q.head == Q.tail) {
        Q.head = Nil;
        Q.tail = Nil;
    } else {
        Q.head = P->next;
    }
    P->next = Nil;
}

void printInfo(queue Q) {
    if (isEmpty(Q)) {
        cout << "Queue kosong" << endl;
    } else {
        address P = Q.head;
        while (P != Nil) {
            cout << P->info << " ";
            P = P->next;
        }
        cout << endl;
    }
}

int nbList(queue Q) {
    int jumlah = 0;
    address P = Q.head;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(queue &Q) {
    address P;
    while (!isEmpty(Q)) {
        deleteQueue(Q, P);
        dealokasi(P);
    }
}
```

#### `main.cpp`
```C++
#include <iostream>
#include "queue.h"
using namespace std;

int main() {
    queue Q;
    address P;

    CreateQueue(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;
    printInfo(Q);

    insert(Q, alokasi(5));
    insert(Q, alokasi(2));
    insert(Q, alokasi(7));
    cout << "Setelah insert 5, 2, 7" << endl;
    printInfo(Q);
    cout << "nbList  : " << nbList(Q) << endl;

    P = findElm(Q, 2);
    if (P != Nil) {
        cout << "findElm(2) ketemu, info = " << P->info << endl;
        cout << "fFindElm : " << fFindElm(Q, P) << endl;
    }
    if (findElm(Q, 9) == Nil) {
        cout << "findElm(9) tidak ketemu" << endl;
    }

    deleteQueue(Q, P);
    cout << "Setelah delete, elemen yang keluar = " << P->info << endl;
    dealokasi(P);
    printInfo(Q);

    delAll(Q);
    cout << "Setelah delAll" << endl;
    printInfo(Q);
    cout << "isEmpty : " << isEmpty(Q) << endl;

    return 0;
}
```

#### Output Guided 1 :

##### Output
![Output Guided 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-8/img/guided1.png)

penjelasan singkat guided 1
Program ini mengimplementasikan ADT queue dengan representasi pointer linked list yang terdiri dari struct elmQ sebagai elemen dan struct queue yang menyimpan head dan tail. Fungsi insert menyisipkan elemen di bagian tail, sedangkan deleteQueue mengambil elemen dari bagian head sesuai prinsip FIFO. Di main, queue dibuat kosong lalu diisi 5, 2, 7, kemudian dicari elemennya dengan findElm dan fFindElm, dihitung jumlahnya dengan nbList, dihapus elemen pertamanya 5, dan terakhir seluruh elemen dihapus dan dikembalikan memorinya menggunakan delAll.

### 2. Queue Representasi Tabel (Array) dengan Data Nama

#### `queue.h`
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

struct queue {
    string nama[MAKSIMAL];
    int head;
    int tail;
};

bool isFull(queue Q);
bool isEmpty(queue Q);
void CreateQueue(queue &Q);
void enQueue(queue &Q, string nama);
void deQueue(queue &Q);
void viewQueue(queue Q);

#endif
```

#### `queue.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

bool isEmpty(queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

//isFull implmenetasi 1 dan 2
bool isFull(queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

// //isFull implementasi 3
// bool isFull(queue Q){
//     if((Q.tail + 1) % MAKSIMAL == Q.head){
//         return true;
//     } else {
//         return false;
//     }
// }

void CreateQueue(queue &Q){ //terbentuk queue dengan head = -1 dan tail = -1 
    Q.head = -1;
    Q.tail = -1;
}
 

//enqueue implementasi 1 dan 2
void enQueue(queue &Q, string nama){
    if(isFull(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmpty(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.nama[Q.tail] = nama;
        cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
    }
}

// //enQueue implementasi 3
// void enQueue(queue &Q, string nama){
//     if(isFull(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmpty(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
//         }
//         Q.nama[Q.tail] = nama;
//         cout << "nama " << nama << " berhasil ditambahkan kedalam queue!" << endl;
//     }
// }

//dequeue implementasi 1
void deQueue(queue &Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
        for(int i = 0; i < Q.tail; i++){
            Q.nama[i] =  Q.nama[i+1];
        }
        Q.tail--;
        if(Q.tail < 0){ //kalo semua isi queue nya udh dikelaurin, set head dan tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
    }
}

// //dequeue implementasi 2
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         Q.head++;
//         if(Q.head > Q.tail){ //kalo elemennya udh abis (head akan lebih 1 dari tail), maka reset ulang head dan tail ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         }
//     }
// }

// //deQueue implementasi 3
// void deQueue(queue &Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         cout << "Mengahapus data " << Q.nama[Q.head] << "..." << endl;
//         if(Q.head == Q.tail){ //kalo elemennya tinggal 1, langsungkan saja head dan tail nya reset ke -1
//             Q.head = -1;
//             Q.tail = -1;
//         } else {
//             Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
//         }
//     }
// }

//viewQueue implementasi 1 dan 2
void viewQueue(queue Q){
    if(isEmpty(Q) == true){
        cout << "Queue kosong!" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << i -  Q.head + 1 << ". " << Q.nama[i] << endl;
        }
    }
    cout << endl;
}

// //viewQueue implementasi 3
// void viewQueue(queue Q){
//     if(isEmpty(Q) == true){
//         cout << "Queue kosong!" << endl;
//     } else {
//         int i = Q.head;
//         int count = 1;
//         while(true){
//             cout << count << ". " << Q.nama[i] << endl;
//             if(i == Q.tail){
//                 break;
//             }
//             i = (i + 1) % MAKSIMAL;
//             count++;
//         }   
//     }
// }
```

#### `main.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    queue Q;

    CreateQueue(Q);
    enQueue(Q, "Dimas");
    enQueue(Q, "Arvin");
    enQueue(Q, "Rizal");
    enQueue(Q, "Hafizh");
    enQueue(Q, "Fathur");
    enQueue(Q, "Daffa");
    cout << endl;

    cout << "--- Isi Queue Setelah enQueue ---" << endl;
    viewQueue(Q);
    cout << endl;

    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    deQueue(Q);
    // deQueue(Q);
    // deQueue(Q);
    cout << endl;

    cout << "--- Isi Queue Setelah deQueue ---" << endl;
    viewQueue(Q);

    return 0;
}
```

#### Output Guided 2 (menggunakan implementasi 1) :

##### Output
![Output Guided 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-8/img/guided2.png)

penjelasan singkat guided 2
Program ini mengimplementasikan queue dengan representasi tabel array berkapasitas MAKSIMAL = 5 yang menyimpan data nama bertipe string. Pada file queue.cpp tersedia tiga implementasi yaitu head diam tail bergerak, head dan tail sama-sama bergerak, serta circular, di mana yang aktif adalah implementasi 1 sementara implementasi lain dijadikan komentar. Saat enQueue dipanggil enam kali, nama keenam Daffa ditolak karena queue sudah penuh. Pada deQueue implementasi 1, elemen paling depan dihapus lalu semua elemen digeser ke depan, sehingga setelah empat kali deQueue hanya tersisa Fathur.

## Unguided

### 1. Buatlah ADT Queue menggunakan array dengan mekanisme Alternatif 1 (head diam, tail bergerak)

#### `queue.h`
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### `queue.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

void CreateQueue(Queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

bool isFullQueue(Queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

void enqueue(Queue &Q, infotype x){
    if(isFullQueue(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmptyQueue(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q){
    if(isEmptyQueue(Q) == true){
        cout << "Queue kosong!" << endl;
        return -1;
    } else {
        infotype x = Q.info[Q.head];
        for(int i = 0; i < Q.tail; i++){
            Q.info[i] = Q.info[i + 1];
        }
        Q.tail--;
        if(Q.tail < 0){
            Q.head = -1;
            Q.tail = -1;
        }
        return x;
    }
}

void printInfo(Queue Q){
    cout << Q.head << " - " << Q.tail << "\t | ";
    if(isEmptyQueue(Q) == true){
        cout << "empty queue" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << Q.info[i] << " ";
        }
        cout << endl;
    }
}
```

#### `main.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    cout << "Hello world!" << endl;
    Queue Q;
    CreateQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue Info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```

#### Output Unguided 1 :

##### Output
![Output Unguided 1](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-8/img/soal1.png)

penjelasan unguided 1
Program ini mengimplementasikan ADT Queue dengan array berukuran 5 menggunakan mekanisme alternatif 1, yaitu head selalu diam di indeks 0 dan hanya tail yang bergerak. Pada enqueue, jika queue kosong maka head dan tail diset ke 0, jika tidak maka tail bertambah satu lalu data disimpan di indeks tail. Pada dequeue, data di indeks head diambil lalu seluruh elemen sesudahnya digeser satu posisi ke depan dan tail dikurangi satu, jika tail menjadi kurang dari 0 maka head dan tail dikembalikan ke -1 sebagai tanda queue kosong. Hal ini terlihat pada output di mana head selalu bernilai 0 selama queue tidak kosong, dan bagian dequeue memiliki kompleksitas yang lebih besar karena adanya proses pergeseran.

### 2. Buatlah implementasi ADT Queue dengan mekanisme Alternatif 2 (head bergerak, tail bergerak)

#### `queue.h`
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### `queue.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

void CreateQueue(Queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

bool isFullQueue(Queue Q){
    if(Q.tail == MAKSIMAL - 1){
        return true;
    } else {
        return false;
    }
}

void enqueue(Queue &Q, infotype x){
    if(isFullQueue(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmptyQueue(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail++;
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q){
    if(isEmptyQueue(Q) == true){
        cout << "Queue kosong!" << endl;
        return -1;
    } else {
        infotype x = Q.info[Q.head];
        Q.head++;
        if(Q.head > Q.tail){ // kalo elemen udh habis, reset head dan tail ke -1
            Q.head = -1;
            Q.tail = -1;
        }
        return x;
    }
}

void printInfo(Queue Q){
    cout << Q.head << " - " << Q.tail << "\t | ";
    if(isEmptyQueue(Q) == true){
        cout << "empty queue" << endl;
    } else {
        for(int i = Q.head; i <= Q.tail; i++){
            cout << Q.info[i] << " ";
        }
        cout << endl;
    }
}
```

#### `main.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    cout << "Hello world!" << endl;
    Queue Q;
    CreateQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue Info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```

#### Output Unguided 2 :

##### Output
![Output Unguided 2](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-8/img/soal2.png)

penjelasan unguided 2
Program ini mengimplementasikan ADT Queue dengan mekanisme alternatif 2, yaitu head dan tail sama-sama bergerak. Proses enqueue sama seperti alternatif 1, sedangkan pada dequeue elemen di indeks head diambil lalu head cukup maju satu posisi tanpa menggeser elemen lain, sehingga lebih efisien. Jika head melebihi tail artinya elemen sudah habis, maka head dan tail dikembalikan ke -1. Pada output terlihat head ikut berpindah (1 - 2, 2 - 2, 2 - 3, dan seterusnya) berbeda dengan alternatif 1 yang selalu 0. Kekurangan dari mekanisme ini adalah kondisi queue penuh semu, yaitu isFullQueue bernilai true ketika tail mencapai indeks terakhir walaupun masih ada ruang kosong di depan head.

### 3. Buatlah implementasi ADT Queue dengan mekanisme Alternatif 3 (head dan tail berputar)

#### `queue.h`
```C++
#ifndef QUEUE_H
#define QUEUE_H

#include <iostream>
using namespace std;

const int MAKSIMAL = 5;

typedef int infotype;

struct Queue {
    infotype info[MAKSIMAL];
    int head;
    int tail;
};

void CreateQueue(Queue &Q);
bool isEmptyQueue(Queue Q);
bool isFullQueue(Queue Q);
void enqueue(Queue &Q, infotype x);
infotype dequeue(Queue &Q);
void printInfo(Queue Q);

#endif
```

#### `queue.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

void CreateQueue(Queue &Q){
    Q.head = -1;
    Q.tail = -1;
}

bool isEmptyQueue(Queue Q){
    if(Q.head == -1 && Q.tail == -1){
        return true;
    } else {
        return false;
    }
}

bool isFullQueue(Queue Q){
    if((Q.tail + 1) % MAKSIMAL == Q.head){
        return true;
    } else {
        return false;
    }
}

void enqueue(Queue &Q, infotype x){
    if(isFullQueue(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmptyQueue(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAKSIMAL; // bergerak melingkar
        }
        Q.info[Q.tail] = x;
    }
}

infotype dequeue(Queue &Q){
    if(isEmptyQueue(Q) == true){
        cout << "Queue kosong!" << endl;
        return -1;
    } else {
        infotype x = Q.info[Q.head];
        if(Q.head == Q.tail){ // kalo elemen tinggal 1, reset head dan tail ke -1
            Q.head = -1;
            Q.tail = -1;
        } else {
            Q.head = (Q.head + 1) % MAKSIMAL; // bergerak melingkar
        }
        return x;
    }
}

void printInfo(Queue Q){
    cout << Q.head << " - " << Q.tail << "\t | ";
    if(isEmptyQueue(Q) == true){
        cout << "empty queue" << endl;
    } else {
        int i = Q.head;
        while(true){
            cout << Q.info[i] << " ";
            if(i == Q.tail){
                break;
            }
            i = (i + 1) % MAKSIMAL;
        }
        cout << endl;
    }
}
```

#### `main.cpp`
```C++
#include "queue.h"
#include <iostream>

using namespace std;

int main(){
    cout << "Hello world!" << endl;
    Queue Q;
    CreateQueue(Q);

    cout << "----------------------" << endl;
    cout << " H - T \t | Queue Info" << endl;
    cout << "----------------------" << endl;

    printInfo(Q);
    enqueue(Q, 5); printInfo(Q);
    enqueue(Q, 2); printInfo(Q);
    enqueue(Q, 7); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);
    enqueue(Q, 4); printInfo(Q);
    dequeue(Q); printInfo(Q);
    dequeue(Q); printInfo(Q);

    return 0;
}
```

#### Output Unguided 3 :

##### Output
![Output Unguided 3](https://github.com/gedeyogesvara-eng/109082500037-GedeYogiYogesvaraDitaDiasta-STD/raw/main/modul-8/img/soal3.png)

penjelasan unguided 3
Program ini mengimplementasikan ADT Queue dengan mekanisme alternatif 3 atau circular queue. Perpindahan tail pada enqueue dan head pada dequeue menggunakan operator modulus % MAKSIMAL sehingga ketika mencapai indeks terakhir posisi berikutnya kembali ke indeks 0. Kondisi penuh dicek dengan (tail + 1) % MAKSIMAL == head, sehingga ruang kosong di depan head dapat dimanfaatkan kembali dan tidak terjadi queue penuh semu seperti pada alternatif 2. Pada skenario main yang diberikan jumlah elemen tidak pernah sampai melewati indeks terakhir, sehingga output yang dihasilkan sama dengan alternatif 2, perbedaannya baru terlihat jika enqueue dilakukan hingga tail melewati indeks 4 dan berputar kembali ke indeks 0.

## Kesimpulan
Praktikum modul 8 ini membahas struktur data queue dengan prinsip FIFO yang diimplementasikan dalam dua representasi, yaitu pointer linked list dan tabel array. Representasi pointer tidak memiliki batas jumlah elemen tetapi memerlukan manajemen memori, sedangkan representasi tabel memiliki kapasitas terbatas. Dari tiga alternatif pada representasi tabel, alternatif 1 paling sederhana tetapi tidak efisien karena harus menggeser elemen saat dequeue, alternatif 2 lebih efisien tetapi bisa mengalami kondisi penuh semu, dan alternatif 3 circular paling efisien karena tanpa pergeseran dan memanfaatkan seluruh ruang array.

## Referensi
[1] Fakultas Informatika. (2026). Modul 8 Queue. Telkom University.
[2] Deitel, P., & Deitel, H. (2016). C++ How to Program (10th ed.). Pearson.