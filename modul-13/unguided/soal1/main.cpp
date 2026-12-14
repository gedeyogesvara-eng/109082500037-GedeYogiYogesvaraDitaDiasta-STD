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
