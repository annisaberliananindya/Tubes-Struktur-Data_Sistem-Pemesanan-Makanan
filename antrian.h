#pragma once
#include "pesanan.h"

void enqueue(Pesanan* p) {
    Node* baru = new Node{p, NULL};
    if (rear == NULL) {
        front = rear = baru;           
    } else {
        rear->next = baru;           
        rear = baru;
    }
}

Pesanan* dequeue() {
    if (front == NULL) return NULL;
    Node* t = front;
    Pesanan* p = t->data;
    front = front->next;
    if (front == NULL) rear = NULL;     
    delete t;                           
    return p;                         
}

void tampilAntrian() {
    if (front == NULL) {
        cout << "Antrian dapur kosong." << endl;
        return;
    }
    int no = 1;
    for (Node* n = front; n != NULL; n = n->next)
        cout << no++ << ". ID " << n->data->id << " | " << n->data->pelanggan
             << " | Meja " << n->data->meja
             << " | Rp" << hitungTotal(n->data) << endl;
}

void hapusDariAntrian(Pesanan* target) {
    Node *cur = front, *prev = NULL;
    while (cur != NULL) {
        if (cur->data == target) {
            Node* hapus = cur;
            cur = cur->next;
            if (prev == NULL) front = cur;
            else prev->next = cur;
            if (hapus == rear) rear = prev;  
            delete hapus;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}
