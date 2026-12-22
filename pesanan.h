#pragma once
#include "menu.h"

void tambahItem(Pesanan* p, Menu* m, int jumlah) {
    for (Item* i = p->item; i != NULL; i = i->next) {
        if (kecil(i->namaMenu) == kecil(m->nama)) {
            i->jumlah += jumlah;        
            return;
        }
    }
    Item* baru = new Item{m->nama, m->harga, jumlah, NULL};
    if (p->item == NULL) {
        p->item = baru;               
    } else {
        Item* t = p->item;
        while (t->next != NULL) t = t->next;
        t->next = baru;                 
    }
}

int hitungTotal(Pesanan* p) {
    int total = 0;
    for (Item* i = p->item; i != NULL; i = i->next)
        total += i->harga * i->jumlah;
    return total;
}

int bacaJumlah() {
    int jumlah = 0;
    while (jumlah <= 0) {
        jumlah = bacaInt("Jumlah porsi: ");
        if (jumlah <= 0) cout << "Jumlah porsi minimal 1." << endl;
    }
    return jumlah;
}

void sambungPesanan(Pesanan* p) {
    p->id = idBerikut++;
    p->next = NULL;
    if (headPesanan == NULL) {
        headPesanan = p;
    } else {
        Pesanan* t = headPesanan;
        while (t->next != NULL) t = t->next;
        t->next = p;
    }
}

Pesanan* cariPesananById(int id) {
    for (Pesanan* p = headPesanan; p != NULL; p = p->next)
        if (p->id == id) return p;
    return NULL;
}

bool ubahJumlahItem(Pesanan* p, string namaMenu, int jumlahBaru) {
    for (Item* i = p->item; i != NULL; i = i->next) {
        if (kecil(i->namaMenu) == kecil(namaMenu)) {
            i->jumlah = jumlahBaru;
            return true;
        }
    }
    return false;
}

bool hapusItem(Pesanan* p, string namaMenu) {
    Item *i = p->item, *prev = NULL;
    while (i != NULL && kecil(i->namaMenu) != kecil(namaMenu)) {
        prev = i;
        i = i->next;
    }
    if (i == NULL) return false;
    if (prev == NULL) p->item = i->next;
    else prev->next = i->next;
    delete i;
    return true;
}

void hapusSemuaItem(Pesanan* p) {
    Item* i = p->item;
    while (i != NULL) {
        Item* t = i;
        i = i->next;
        delete t;
    }
    p->item = NULL;
}

void tampilDetailPesanan(Pesanan* p) {
    cout << "ID " << p->id << " | " << p->pelanggan << " | Meja " << p->meja
         << " | " << p->status << endl;
    int no = 1;
    for (Item* i = p->item; i != NULL; i = i->next)
        cout << "   " << no++ << ". " << left << setw(20) << i->namaMenu
             << " x" << i->jumlah << "  Rp" << i->harga * i->jumlah << endl;
    cout << "   Total: Rp" << hitungTotal(p) << endl;
}
