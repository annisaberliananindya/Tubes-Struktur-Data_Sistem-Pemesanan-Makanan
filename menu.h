#pragma once
#include "helper.h"

void tambahMenu(string nama, string kategori, int harga) {
    Menu* baru = new Menu{nama, kategori, harga, NULL};
    if (headMenu == NULL) {
        headMenu = baru;               
    } else {
        Menu* p = headMenu;
        while (p->next != NULL) p = p->next;
        p->next = baru;                 
    }
}

bool hapusMenu(string nama) {
    Menu *p = headMenu, *prev = NULL;
    while (p != NULL && kecil(p->nama) != kecil(nama)) {
        prev = p;                      
        p = p->next;
    }
    if (p == NULL) return false;       
    if (prev == NULL) headMenu = p->next;
    else prev->next = p->next;             
    delete p;                           
    return true;
}

void statistikMenu() {
    if (headMenu == NULL) {           
        cout << "Belum ada menu." << endl;
        return;
    }
    int jumlah = 0, total = 0;
    Menu* termurah = headMenu;        
    Menu* termahal = headMenu;
    for (Menu* m = headMenu; m != NULL; m = m->next) {
        jumlah++;                      
        total += m->harga;            
        if (m->harga < termurah->harga) termurah = m;  
        if (m->harga > termahal->harga) termahal = m;  
    }
    cout << "Total menu      : " << jumlah << endl;
    cout << "Rata-rata harga : Rp" << total / jumlah << endl;
    cout << "Termurah        : " << termurah->nama
         << " (Rp" << termurah->harga << ")" << endl;
    cout << "Termahal        : " << termahal->nama
         << " (Rp" << termahal->harga << ")" << endl;
}

Menu* cariMenuByNama(string nama) {
    for (Menu* m = headMenu; m != NULL; m = m->next)
        if (kecil(m->nama) == kecil(nama)) return m;
    return NULL;
}

string pilihKategori() {
    const string daftar[4] = {"Makanan Utama", "Appetizer", "Minuman", "Dessert"};
    cout << "Kategori:" << endl;
    for (int i = 0; i < 4; i++) cout << "  " << i + 1 << ". " << daftar[i] << endl;
    int pilih = 0;
    while (pilih < 1 || pilih > 4) pilih = bacaInt("Pilih kategori (1-4): ");
    return daftar[pilih - 1];
}

void menuTambahMenu() {
    string nama = bacaBaris("Nama menu: ");
    if (nama.empty()) {
        cout << "Nama menu tidak boleh kosong." << endl;
        return;
    }
    Menu* ada = cariMenuByNama(nama);
    if (ada != NULL) {
        cout << "Menu sudah terdaftar, data akan diperbarui." << endl;
        ada->kategori = pilihKategori();
        ada->harga = bacaInt("Harga baru (Rp): ");
        cout << "Data menu berhasil diperbarui." << endl;
    } else {
        string kategori = pilihKategori();
        int harga = bacaInt("Harga (Rp): ");
        tambahMenu(nama, kategori, harga);
        cout << "Menu berhasil ditambahkan." << endl;
    }
}

void tampilMenu() {
    if (headMenu == NULL) {
        cout << "Daftar menu masih kosong." << endl;
        return;
    }
    cout << left << setw(4) << "No" << setw(24) << "Nama Menu"
         << setw(16) << "Kategori" << "Harga" << endl;
    cout << string(54, '-') << endl;
    int no = 1;
    for (Menu* m = headMenu; m != NULL; m = m->next)
        cout << left << setw(4) << no++ << setw(24) << m->nama
             << setw(16) << m->kategori << "Rp" << m->harga << endl;
}

void ubahMenu() {
    Menu* m = cariMenuByNama(bacaBaris("Nama menu yang diubah: "));
    if (m == NULL) {
        cout << "Menu tidak ditemukan." << endl;
        return;
    }
    cout << "1. Ubah harga" << endl << "2. Ubah kategori" << endl;
    int pilih = bacaInt("Pilihan: ");
    if (pilih == 1) {
        m->harga = bacaInt("Harga baru (Rp): ");
        cout << "Harga berhasil diubah." << endl;
    } else if (pilih == 2) {
        m->kategori = pilihKategori();
        cout << "Kategori berhasil diubah." << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

void cariMenu() {
    cout << "Cari berdasarkan: 1. Nama  2. Kategori  3. Harga maksimal" << endl;
    int pilih = bacaInt("Pilihan: ");
    string kunci;
    int batas = 0;
    if (pilih == 1) kunci = kecil(bacaBaris("Kata kunci nama: "));
    else if (pilih == 2) kunci = kecil(pilihKategori());
    else if (pilih == 3) batas = bacaInt("Harga maksimal (Rp): ");
    else {
        cout << "Pilihan tidak valid." << endl;
        return;
    }
    int ketemu = 0;
    for (Menu* m = headMenu; m != NULL; m = m->next) {
        bool cocok = false;
        if (pilih == 1) cocok = kecil(m->nama).find(kunci) != string::npos;
        else if (pilih == 2) cocok = kecil(m->kategori) == kunci;
        else cocok = m->harga <= batas;
        if (cocok) {
            cout << " - " << m->nama << " (" << m->kategori
                 << ", Rp" << m->harga << ")" << endl;
            ketemu++;
        }
    }
    if (ketemu == 0) cout << "Tidak ada menu yang cocok." << endl;
    else cout << "Ditemukan " << ketemu << " menu." << endl;
}

void jumlahPerKategori() {
    const string daftar[4] = {"Makanan Utama", "Appetizer", "Minuman", "Dessert"};
    int hitung[4] = {0, 0, 0, 0};
    for (Menu* m = headMenu; m != NULL; m = m->next)
        for (int i = 0; i < 4; i++)
            if (m->kategori == daftar[i]) hitung[i]++;
    cout << "Jumlah menu per kategori:" << endl;
    for (int i = 0; i < 4; i++)
        cout << "  " << left << setw(16) << daftar[i] << ": " << hitung[i] << endl;
}

void isiMenuAwal() {
    tambahMenu("Nasi Goreng", "Makanan Utama", 20000);
    tambahMenu("Ayam Bakar", "Makanan Utama", 30000);
    tambahMenu("Kentang Goreng", "Appetizer", 18000);
    tambahMenu("Es Teh Manis", "Minuman", 5000);
    tambahMenu("Jus Jeruk", "Minuman", 12000);
    tambahMenu("Puding Coklat", "Dessert", 24000);
}