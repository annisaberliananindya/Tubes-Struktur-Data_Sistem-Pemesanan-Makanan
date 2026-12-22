#pragma once
#include "antrian.h"
#include "riwayat.h"

void buatPesanan() {
    string pelanggan = bacaBaris("Nama pelanggan: ");
    if (pelanggan.empty()) {
        cout << "Nama pelanggan tidak boleh kosong." << endl;
        return;
    }
    int meja = bacaInt("Nomor meja: ");
    Pesanan* p = new Pesanan{0, pelanggan, meja, "Menunggu", NULL, NULL};

    do {
        tampilMenu();
        string nama = bacaBaris("Nama menu (kosongkan untuk selesai): ");
        if (nama.empty()) break;
        Menu* m = cariMenuByNama(nama);
        if (m == NULL) {
            cout << "Menu tidak ditemukan. Coba lagi." << endl;
            continue;
        }
        tambahItem(p, m, bacaJumlah());
        cout << "Item ditambahkan." << endl;
    } while (true);

    if (p->item == NULL) {           
        delete p;
        cout << "Pesanan dibatalkan karena tidak ada item." << endl;
        return;
    }
    sambungPesanan(p);                  
    enqueue(p);                       
    cout << "Pesanan ID " << p->id << " dibuat. Total: Rp"
         << hitungTotal(p) << endl;
}

void lihatPesanan() {
    if (headPesanan == NULL) {
        cout << "Belum ada pesanan." << endl;
        return;
    }
    for (Pesanan* p = headPesanan; p != NULL; p = p->next)
        cout << "ID " << p->id << " | " << left << setw(14) << p->pelanggan
             << " | Meja " << p->meja << " | " << setw(8) << p->status
             << " | Rp" << hitungTotal(p) << endl;
    int id = bacaInt("Lihat detail ID pesanan (0 = kembali): ");
    if (id == 0) return;
    Pesanan* p = cariPesananById(id);
    if (p == NULL) cout << "Pesanan tidak ditemukan." << endl;
    else tampilDetailPesanan(p);
}

void ubahPesanan() {
    Pesanan* p = cariPesananById(bacaInt("ID pesanan: "));
    if (p == NULL) {
        cout << "Pesanan tidak ditemukan." << endl;
        return;
    }
    if (p->status != "Menunggu") {
        cout << "Pesanan sudah selesai. Batalkan selesai lebih dulu untuk mengubahnya." << endl;
        return;
    }
    tampilDetailPesanan(p);
    cout << "1. Tambah item" << endl << "2. Ubah jumlah item" << endl
         << "3. Hapus item" << endl;
    int pilih = bacaInt("Pilihan: ");
    if (pilih == 1) {
        tampilMenu();
        Menu* m = cariMenuByNama(bacaBaris("Nama menu: "));
        if (m == NULL) {
            cout << "Menu tidak ditemukan." << endl;
            return;
        }
        tambahItem(p, m, bacaJumlah());
        cout << "Item ditambahkan." << endl;
    } else if (pilih == 2) {
        string nama = bacaBaris("Nama menu pada pesanan: ");
        if (ubahJumlahItem(p, nama, bacaJumlah())) cout << "Jumlah diubah." << endl;
        else cout << "Item tidak ditemukan di pesanan ini." << endl;
    } else if (pilih == 3) {
        if (p->item->next == NULL) {
            cout << "Pesanan harus punya minimal 1 item. Gunakan Hapus Pesanan." << endl;
            return;
        }
        if (hapusItem(p, bacaBaris("Nama menu yang dihapus: "))) cout << "Item dihapus." << endl;
        else cout << "Item tidak ditemukan di pesanan ini." << endl;
    } else {
        cout << "Pilihan tidak valid." << endl;
    }
}

bool hapusPesanan(int id) {
    Pesanan *p = headPesanan, *prev = NULL;
    while (p != NULL && p->id != id) {
        prev = p;
        p = p->next;
    }
    if (p == NULL) return false;
    hapusDariAntrian(p);
    hapusDariRiwayat(p);
    if (prev == NULL) headPesanan = p->next;
    else prev->next = p->next;
    hapusSemuaItem(p);
    delete p;
    return true;
}

void cariPesanan() {
    cout << "Cari berdasarkan: 1. ID  2. Nama pelanggan  3. Nama menu" << endl;
    int pilih = bacaInt("Pilihan: ");
    int idCari = 0;
    string kunci;
    if (pilih == 1) idCari = bacaInt("ID pesanan: ");
    else if (pilih == 2) kunci = kecil(bacaBaris("Nama pelanggan: "));
    else if (pilih == 3) kunci = kecil(bacaBaris("Nama menu: "));
    else {
        cout << "Pilihan tidak valid." << endl;
        return;
    }
    int ketemu = 0;
    for (Pesanan* p = headPesanan; p != NULL; p = p->next) {
        bool cocok = false;
        if (pilih == 1) cocok = (p->id == idCari);
        else if (pilih == 2) cocok = kecil(p->pelanggan).find(kunci) != string::npos;
        else {
            for (Item* i = p->item; i != NULL; i = i->next)
                if (kecil(i->namaMenu).find(kunci) != string::npos) cocok = true;
        }
        if (cocok) {
            tampilDetailPesanan(p);
            ketemu++;
        }
    }
    if (ketemu == 0) cout << "Tidak ada pesanan yang cocok." << endl;
}

void prosesPesanan() {
    Pesanan* p = dequeue();
    if (p == NULL) {
        cout << "Antrian dapur kosong." << endl;
        return;
    }
    p->status = "Selesai";
    push(p);
    cout << "Pesanan ID " << p->id << " (" << p->pelanggan
         << ") selesai diproses." << endl;
}

void batalkanSelesai() {
    Pesanan* p = pop();
    if (p == NULL) {
        cout << "Riwayat kosong, tidak ada yang dibatalkan." << endl;
        return;
    }
    p->status = "Menunggu";
    enqueue(p);
    cout << "Penyelesaian pesanan ID " << p->id
         << " dibatalkan, pesanan kembali ke belakang antrian." << endl;
}

void statistikPesanan() {
    if (headPesanan == NULL) {
        cout << "Belum ada pesanan." << endl;
        return;
    }
    int jumlah = 0, menunggu = 0, selesai = 0, pendapatan = 0, totalSemua = 0;
    Pesanan* terbesar = headPesanan;
    Pesanan* terkecil = headPesanan;
    for (Pesanan* p = headPesanan; p != NULL; p = p->next) {
        int nilai = hitungTotal(p);
        jumlah++;                            
        totalSemua += nilai;                   
        if (p->status == "Selesai") {
            selesai++;
            pendapatan += nilai;              
        } else {
            menunggu++;
        }
        if (nilai > hitungTotal(terbesar)) terbesar = p;   
        if (nilai < hitungTotal(terkecil)) terkecil = p;    
    }
    Menu* terlaris = NULL;
    int porsiMax = 0;
    for (Menu* m = headMenu; m != NULL; m = m->next) {
        int porsi = 0;
        for (Pesanan* p = headPesanan; p != NULL; p = p->next)
            for (Item* i = p->item; i != NULL; i = i->next)
                if (kecil(i->namaMenu) == kecil(m->nama)) porsi += i->jumlah;
        if (porsi > porsiMax) {
            porsiMax = porsi;
            terlaris = m;
        }
    }
    cout << "Total pesanan       : " << jumlah << endl;
    cout << "Menunggu / Selesai  : " << menunggu << " / " << selesai << endl;
    cout << "Pendapatan (selesai): Rp" << pendapatan << endl;
    cout << "Rata-rata nilai     : Rp" << totalSemua / jumlah << endl;
    cout << "Pesanan terbesar    : ID " << terbesar->id
         << " (Rp" << hitungTotal(terbesar) << ")" << endl;
    cout << "Pesanan terkecil    : ID " << terkecil->id
         << " (Rp" << hitungTotal(terkecil) << ")" << endl;
    if (terlaris != NULL)
        cout << "Menu terlaris       : " << terlaris->nama
             << " (" << porsiMax << " porsi)" << endl;
}