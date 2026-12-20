#include <iostream>
#include "mll.h"
using namespace std;

void menuPesanan() {
    int pilihan;
    do {
        cout << "\n========== PENGELOLAAN PESANAN ==========" << endl;
        cout << "1. Menambahkan Pesanan" << endl;
        cout << "2. Menghapus Pesanan" << endl;
        cout << "3. Mencari Pesanan" << endl;
        cout << "4. Menampilkan Semua Pesanan" << endl;
        cout << "5. Menampilkan Semua Pesanan beserta Menunya" << endl;
        cout << "6. Menghitung Detail pada Setiap Pesanan" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: insertParent(); break;
            case 2: deleteParent(); break;
            case 3: findParentMenu(); break;
            case 4: showAllParent(); break;
            case 5: showAllParentWithChild(); break;
            case 6: countRelationPerParent(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
}

void menuMenu() {
    int pilihan;
    do {
        cout << "\n========== PENGELOLAAN MENU ==========" << endl;
        cout << "1. Menampilkan Semua Menu" << endl;
        cout << "2. Menambahkan Menu" << endl;
        cout << "3. Menghapus Menu" << endl;
        cout << "4. Mencari Menu" << endl;
        cout << "5. Menampilkan Menu beserta Pesanannya" << endl;
        cout << "6. Menghitung Jumlah Pesanan pada Menu Tertentu" << endl;
        cout << "7. Menghitung Menu yang Belum Dipesan" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: showAllChild(); break;
            case 2: insertChild(); break;
            case 3: deleteChild(); break;
            case 4: findChildMenu(); break;
            case 5: showAllChildWithParent(); break;
            case 6: countRelationOfChild(); break;
            case 7: countChildWithoutRelation(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
}

void menuDetailPesanan() {
    int pilihan;
    do {
        cout << "\n========== PENGELOLAAN DETAIL PESANAN ==========" << endl;
        cout << "1. Menambahkan Detail Pesanan" << endl;
        cout << "2. Menghapus Detail Pesanan" << endl;
        cout << "3. Mencari Detail Pesanan" << endl;
        cout << "4. Menampilkan Menu dari Pesanan Tertentu" << endl;
        cout << "5. Menampilkan Pesanan dari Menu Tertentu" << endl;
        cout << "6. Mengubah Detail Pesanan / Mengganti Menu" << endl;
        cout << "0. Kembali ke Menu Utama" << endl;
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: insertRelation(); break;
            case 2: deleteRelation(); break;
            case 3: findRelationMenu(); break;
            case 4: showChildFromParent(); break;
            case 5: showParentFromChild(); break;
            case 6: editRelation(); break;
            case 0: break;
            default: cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);
}

int main() {
    int pilihan;
    loadData();

    do {
        cout << "\n===============================================\n";
        cout << "       SISTEM PENGELOLAAN CAFE\n";
        cout << "===============================================\n";
        cout << "1. Pengelolaan Pesanan\n";
        cout << "2. Pengelolaan Menu\n";
        cout << "3. Pengelolaan Detail Pesanan\n";
        cout << "0. Simpan dan Keluar\n";
        cout << "===============================================\n";
        pilihan = inputInt("Pilih menu: ");

        switch (pilihan) {
            case 1: menuPesanan(); break;
            case 2: menuMenu(); break;
            case 3: menuDetailPesanan(); break;
            case 0:
                saveData();
                cout << "Data berhasil disimpan. Program selesai. Terima kasih!\n";
                break;
            default:
                cout << "Pilihan tidak valid!\n";
        }
    } while (pilihan != 0);

    return 0;
}
