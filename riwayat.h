#pragma once
#include "pesanan.h"

void push(Pesanan* p) {
    topRiwayat = new Node{p, topRiwayat};
}

Pesanan* pop() {
    if (topRiwayat == NULL) return NULL;
    Node* t = topRiwayat;
    Pesanan* p = t->data;
    topRiwayat = t->next;
    delete t;                         
    return p;
}

void tampilRiwayat() {
    if (topRiwayat == NULL) {
        cout << "Riwayat pesanan selesai masih kosong." << endl;
        return;
    }
    int no = 1;
    for (Node* n = topRiwayat; n != NULL; n = n->next)
        cout << no++ << ". ID " << n->data->id << " | " << n->data->pelanggan
             << " | Meja " << n->data->meja
             << " | Rp" << hitungTotal(n->data) << endl;
}

void hapusDariRiwayat(Pesanan* target) {
    Node *cur = topRiwayat, *prev = NULL;
    while (cur != NULL) {
        if (cur->data == target) {
            Node* hapus = cur;
            cur = cur->next;
            if (prev == NULL) topRiwayat = cur;
            else prev->next = cur;
            delete hapus;
        } else {
            prev = cur;
            cur = cur->next;
        }
    }
}