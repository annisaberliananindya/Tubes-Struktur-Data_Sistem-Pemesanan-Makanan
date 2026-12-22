#include "operasi_pesanan.h"

void bebaskanSemua() {
    while (dequeue() != NULL) {}      
    while (pop() != NULL) {}          
    while (headPesanan != NULL) {
        Pesanan* t = headPesanan;
        headPesanan = t->next;
        hapusSemuaItem(t);           
        delete t;                    
    }
    while (headMenu != NULL) {
        Menu* t = headMenu;
        headMenu = t->next;
        delete t;
    }
}

void submenuMenu() {
    int pilih;
    do {
        cout << endl << "=== KELOLA MENU ===" << endl
             << "1. Tambah menu" << endl << "2. Lihat menu" << endl
             << "3. Ubah menu" << endl << "4. Hapus menu" << endl
             << "5. Cari menu" << endl << "6. Statistik menu" << endl
             << "0. Kembali" << endl;
        pilih = bacaInt("Pilihan: ");
        if (pilih == 1) menuTambahMenu();
        else if (pilih == 2) tampilMenu();
        else if (pilih == 3) ubahMenu();
        else if (pilih == 4) {
            if (hapusMenu(bacaBaris("Nama menu yang dihapus: "))) cout << "Menu berhasil dihapus." << endl;
            else cout << "Menu tidak ditemukan." << endl;
        }
        else if (pilih == 5) cariMenu();
        else if (pilih == 6) { statistikMenu(); jumlahPerKategori(); }
        else if (pilih != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilih != 0);
}

void submenuPesanan() {
    int pilih;
    do {
        cout << endl << "=== KELOLA PESANAN ===" << endl
             << "1. Buat pesanan" << endl << "2. Lihat pesanan" << endl
             << "3. Ubah pesanan" << endl << "4. Hapus pesanan" << endl
             << "5. Cari pesanan" << endl << "6. Statistik pesanan" << endl
             << "0. Kembali" << endl;
        pilih = bacaInt("Pilihan: ");
        if (pilih == 1) buatPesanan();
        else if (pilih == 2) lihatPesanan();
        else if (pilih == 3) ubahPesanan();
        else if (pilih == 4) {
            if (hapusPesanan(bacaInt("ID pesanan yang dihapus: "))) cout << "Pesanan berhasil dihapus." << endl;
            else cout << "Pesanan tidak ditemukan." << endl;
        }
        else if (pilih == 5) cariPesanan();
        else if (pilih == 6) statistikPesanan();
        else if (pilih != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilih != 0);
}

void submenuDapur() {
    int pilih;
    do {
        cout << endl << "=== DAPUR ===" << endl
             << "1. Lihat antrian" << endl
             << "2. Proses pesanan terdepan" << endl
             << "3. Lihat riwayat selesai" << endl
             << "4. Batalkan selesai terakhir" << endl
             << "0. Kembali" << endl;
        pilih = bacaInt("Pilihan: ");
        if (pilih == 1) tampilAntrian();
        else if (pilih == 2) prosesPesanan();
        else if (pilih == 3) tampilRiwayat();
        else if (pilih == 4) batalkanSelesai();
        else if (pilih != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilih != 0);
}

int main() {
    isiMenuAwal();
    int pilih;
    do {
        cout << endl << "===== SISTEM PEMESANAN MAKANAN RESTORAN =====" << endl
             << "1. Kelola Menu" << endl << "2. Kelola Pesanan" << endl
             << "3. Dapur" << endl << "0. Keluar" << endl;
        pilih = bacaInt("Pilihan: ");
        if (pilih == 1) submenuMenu();
        else if (pilih == 2) submenuPesanan();
        else if (pilih == 3) submenuDapur();
        else if (pilih != 0) cout << "Pilihan tidak valid." << endl;
    } while (pilih != 0);
    bebaskanSemua();
    cout << "Terima kasih." << endl;
    return 0;
}