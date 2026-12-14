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
