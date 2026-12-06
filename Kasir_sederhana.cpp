
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

struct Menu {
    string nama;
    int harga;
};

Menu daftarMenu[100] = {
    {"Nasi Goreng", 15000},
    {"Mie Goreng", 12000},
    {"Ayam Geprek", 18000},
    {"Es Teh", 5000},
    {"Jus Jeruk", 8000}
};

int jumlahMenu = 5;
const string PIN = "240882123";

void tampilMenu() {
    cout << "========== DAFTAR MENU ==========" << endl;
    cout << left << setw(5) << "No"
         << setw(20) << "Nama Menu"
         << "Harga" << endl;

    for (int i = 0; i < jumlahMenu; i++) {
        cout << left << setw(5) << i + 1
             << setw(20) << daftarMenu[i].nama
             << "Rp " << daftarMenu[i].harga << endl;
    }
}

void tambahMenu() {
    if (jumlahMenu >= 100) {
        cout << "Kapasitas menu penuh!" << endl;
        return;
    }

    cout << "========== TAMBAH MENU ==========" << endl;

    cout << "Nama menu : ";
    getline(cin >> ws, daftarMenu[jumlahMenu].nama);

    cout << "Harga     : Rp ";
    cin >> daftarMenu[jumlahMenu].harga;

    if (daftarMenu[jumlahMenu].harga <= 0) {
        cout << "Harga tidak valid!" << endl;
        return;
    }

    jumlahMenu++;

    cout << "Menu berhasil ditambahkan!" << endl;
}

void ubahMenu() {
    tampilMenu();

    int nomor;
    cout << "Masukkan nomor menu yang ingin diubah: ";
    cin >> nomor;

    if (nomor < 1 || nomor > jumlahMenu) {
        cout << "Nomor menu tidak ditemukan!" << endl;
        return;
    }

    cout << "Nama baru : ";
    getline(cin >> ws, daftarMenu[nomor - 1].nama);

    cout << "Harga baru: Rp ";
    cin >> daftarMenu[nomor - 1].harga;

    if (daftarMenu[nomor - 1].harga <= 0) {
        cout << "Harga tidak valid!" << endl;
        return;
    }

    cout << "Menu berhasil diperbarui!" << endl;
}

void hapusMenu() {
    tampilMenu();

    int nomor;
    cout << "Masukkan nomor menu yang ingin dihapus: ";
    cin >> nomor;

    if (nomor < 1 || nomor > jumlahMenu) {
        cout << "Nomor menu tidak ditemukan!" << endl;
        return;
    }

    for (int i = nomor - 1; i < jumlahMenu - 1; i++) {
        daftarMenu[i] = daftarMenu[i + 1];
    }

    jumlahMenu--;

    cout << "Menu berhasil dihapus!" << endl;
}

void transaksi() {
    if (jumlahMenu == 0) {
        cout << "Belum ada menu tersedia!\n";
        return;
    }

    int pilihan, jumlah;
    int total = 0;

    int belanja[100] = {};
    int hargaSatuan[100] = {};

    char lanjut;

    cout << "========== TRANSAKSI KASIR ==========" << endl;

    do {
        tampilMenu();

        cout << "\nPilih nomor menu: ";
        cin >> pilihan;

        if (pilihan < 1 || pilihan > jumlahMenu) {
            cout << "Pilihan tidak valid!" << endl;
            continue;
        }

        cout << "Jumlah pembelian: ";
        cin >> jumlah;

        if (jumlah <= 0) {
            cout << "Jumlah tidak valid!" << endl;
            continue;
        }

        int index = pilihan - 1;

        belanja[index] += jumlah;
        hargaSatuan[index] = daftarMenu[index].harga;

        cout << "Berhasil ditambahkan ke keranjang!" << endl;

        cout << "Tambah pesanan lagi? (y/n): ";
        cin >> lanjut;

    } while (lanjut == 'y' || lanjut == 'Y');

    cout << "========== STRUK PEMBELIAN ==========" << endl;
    cout << left << setw(20) << "Nama Menu"
         << setw(8) << "Jumlah"
         << "Subtotal" << endl;

    for (int i = 0; i < jumlahMenu; i++) {
        if (belanja[i] > 0) {
            int subtotal = belanja[i] * hargaSatuan[i];
            total += subtotal;

            cout << left << setw(20) << daftarMenu[i].nama
                 << setw(8) << belanja[i]
                 << "Rp " << subtotal << endl;
        }
    }

    cout << "------------------------------------" <<  endl;
    cout << "Total Belanja : Rp " << total << endl;

    int bayar;
    cout << "Uang Pembayaran: Rp ";
    cin >> bayar;

    if (bayar < total) {
        cout << "Uang kurang Rp " << total - bayar << endl;
        cout << "Transaksi belum selesai." << endl;
        return;
    }

    cout << "Kembalian     : Rp " << bayar - total << endl;
    cout << "====================================" << endl;
    cout << "Terima kasih telah berbelanja brayyy" << endl;
}

int main() {
    string pin;
    int pilihan;

    cout << "====================================" << endl;
    cout << "       SISTEM KASIR SEDERHANA       " << endl;
    cout << "====================================" << endl;

    int percobaan = 0;

    while (percobaan < 3) {
        cout << "Masukkan PIN akses: ";
        cin >> pin;

        if (pin == PIN) {
            cout << "Login berhasil!" << endl;
            break;
        } else {
            percobaan++;
            cout << "PIN salah! Sisa percobaan: "
                 << 3 - percobaan << endl;
        }
    }

    if (percobaan == 3) {
        cout << "Akses ditolak. Program dihentikan." << endl;
        return 0;
    }

    do {
        cout << "========== MENU UTAMA ==========" << endl;
        cout << "1. Daftar Menu" << endl;
        cout << "2. Tambah Menu" << endl;
        cout << "3. Ubah Menu" << endl;
        cout << "4. Hapus Menu" << endl;
        cout << "5. Transaksi" << endl;
        cout << "6. Keluar" << endl;
        cout << "================================" << endl;

        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
            case 1:
                tampilMenu();
                break;

            case 2:
                tambahMenu();
                break;

            case 3:
                ubahMenu();
                break;

            case 4:
                hapusMenu();
                break;

            case 5:
                transaksi();
                break;

            case 6:
                cout << "Terima kasih!" << endl;
                cout << "Program kasir selesai." << endl;
                break;

            default:
                cout << "Pilihan tidak tersedia!" << endl;
        }

    } while (pilihan != 6);

    return 0;
}
