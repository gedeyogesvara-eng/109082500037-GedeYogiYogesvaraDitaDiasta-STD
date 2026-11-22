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

// // isFull soal 1 & 2
// bool isFullQueue(Queue Q){
//     if(Q.tail == MAKSIMAL - 1){
//         return true;
//     } else {
//         return false;
//     }
// }

// isFull soal 3
bool isFullQueue(Queue Q){
    if((Q.tail + 1) % MAKSIMAL == Q.head){
        return true;
    } else {
        return false;
    }
}

// // enqueue soal 1 & 2
// void enqueue(Queue &Q, infotype x){
//     if(isFullQueue(Q) == true){
//         cout << "Queue sudah penuh!" << endl;
//     } else {
//         if(isEmptyQueue(Q) == true){
//             Q.head = Q.tail = 0;
//         } else {
//             Q.tail++;
//         }
//         Q.info[Q.tail] = x;
//     }
// }

// enqueue soal 3
void enqueue(Queue &Q, infotype x){
    if(isFullQueue(Q) == true){
        cout << "Queue sudah penuh!" << endl;
    } else {
        if(isEmptyQueue(Q) == true){
            Q.head = Q.tail = 0;
        } else {
            Q.tail = (Q.tail + 1) % MAKSIMAL;
        }
        Q.info[Q.tail] = x;
    }
}

// // dequeue soal 1
// infotype dequeue(Queue &Q){
//     if(isEmptyQueue(Q) == true){
//         cout << "Queue kosong!" << endl;
//         return -1;
//     } else {
//         infotype x = Q.info[Q.head];
//         for(int i = 0; i < Q.tail; i++){
//             Q.info[i] = Q.info[i + 1];
//         }
//         Q.tail--;
//         if(Q.tail < 0){
//             Q.head = -1;
//             Q.tail = -1;
//         }
//         return x;
//     }
// }

// // dequeue soal 2
// infotype dequeue(Queue &Q){
//     if(isEmptyQueue(Q) == true){
//         cout << "Queue kosong!" << endl;
//         return -1;
//     } else {
//         infotype x = Q.info[Q.head];
//         Q.head++;
//         if(Q.head > Q.tail){
//             Q.head = -1;
//             Q.tail = -1;
//         }
//         return x;
//     }
// }

// dequeue soal 3
infotype dequeue(Queue &Q){
    if(isEmptyQueue(Q) == true){
        cout << "Queue kosong!" << endl;
        return -1;
    } else {
        infotype x = Q.info[Q.head];
        if(Q.head == Q.tail){
            Q.head = -1;
            Q.tail = -1;
        } else {
            Q.head = (Q.head + 1) % MAKSIMAL;
        }
        return x;
    }
}

// // printInfo soal 1 & 2
// void printInfo(Queue Q){
//     cout << Q.head << " - " << Q.tail << "\t | ";
//     if(isEmptyQueue(Q) == true){
//         cout << "empty queue" << endl;
//     } else {
//         for(int i = Q.head; i <= Q.tail; i++){
//             cout << Q.info[i] << " ";
//         }
//         cout << endl;
//     }
// }

// printInfo soal 3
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