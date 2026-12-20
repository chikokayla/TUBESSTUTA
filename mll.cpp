#include "mll.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <cstdlib>
using namespace std;
Pesanan* firstPesanan = nullptr;
Menu* firstMenu = nullptr;

// Folder data: dicari otomatis supaya program tetap membaca data
// walaupun cafe.exe dijalankan dari bin/Debug (bukan dari folder proyek)
string dataDir = "data/";

void tentukanFolderData() {
    const char* kandidat[3] = {"data/", "../data/", "../../data/"};
    for (int i = 0; i < 3; i++) {
        ifstream tes((string(kandidat[i]) + "menu.txt").c_str());
        if (tes) {
            dataDir = kandidat[i];
            return;
        }
    }
    cout << "Peringatan: folder data tidak ditemukan. Jalankan program dari folder proyek (cafe).\n";
}

// Jika input berakhir (EOF) program disimpan dan ditutup agar tidak looping
void hentikanJikaEOF() {
    if (cin.eof()) {
        cout << "\nInput berakhir. Menyimpan data dan menutup program.\n";
        saveData();
        exit(0);
    }
}

// Membaca bilangan bulat; mengembalikan false jika input bukan angka valid
bool bacaInt(int &nilai) {
    cin >> nilai;
    bool valid = !cin.fail();
    if (!valid) hentikanJikaEOF();
    cin.clear();
    string sisa;
    getline(cin, sisa);
    for (size_t i = 0; i < sisa.size(); i++) {
        if (sisa[i] != ' ' && sisa[i] != '\t' && sisa[i] != '\r') valid = false;
    }
    return valid;
}

bool bacaFloat(float &nilai) {
    cin >> nilai;
    bool valid = !cin.fail();
    if (!valid) hentikanJikaEOF();
    cin.clear();
    string sisa;
    getline(cin, sisa);
    for (size_t i = 0; i < sisa.size(); i++) {
        if (sisa[i] != ' ' && sisa[i] != '\t' && sisa[i] != '\r') valid = false;
    }
    return valid;
}

// Meminta input angka sampai pengguna memasukkan angka yang valid
int inputInt(const string &label) {
    int nilai;
    cout << label;
    while (!bacaInt(nilai)) {
        cout << "Input harus berupa angka bulat! Coba lagi.\n" << label;
    }
    return nilai;
}

float inputFloat(const string &label) {
    float nilai;
    cout << label;
    while (!bacaFloat(nilai)) {
        cout << "Input harus berupa angka! Coba lagi.\n" << label;
    }
    return nilai;
}

// Mengecek apakah sebuah menu sudah ada pada list relasi milik parent
bool parentHasChild(Pesanan* parent, Menu* child) {
    Relasi* r = parent->firstRelasi;
    while (r != nullptr) {
        if (r->child == child) {
            return true;
        }
        r = r->next;
    }
    return false;
}
void saveData() {
    ofstream fileMenu((dataDir + "menu.txt").c_str());
    ofstream filePesanan((dataDir + "pesanan.txt").c_str());
    ofstream fileDetail((dataDir + "detail_pesanan.txt").c_str());
    if (!fileMenu || !filePesanan || !fileDetail) {
        cout << "Peringatan: file data tidak dapat dibuka. Periksa folder data.\n";
        return;
    }
    Menu* c = firstMenu;
    while (c != nullptr) {
        fileMenu << c->idMenu << '|'
                 << c->namaMenu << '|'
                 << c->kategoriMenu << '|'
                 << c->hargaMenu << '|'
                 << c->stokMenu << '\n';
        c = c->next;
    }
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        filePesanan << p->idPesanan << '|'
                    << p->namaPelanggan << '|'
                    << p->tanggalPesanan << '|'
                    << p->totalPembayaran << '|'
                    << p->statusPesanan << '\n';
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->child != nullptr) {
                fileDetail << r->idDetail << '|'
                           << p->idPesanan << '|'
                           << r->child->idMenu << '|'
                           << r->jumlahPesanan << '|'
                           << r->hargaSaatTransaksi << '|'
                           << r->subtotal << '\n';
            }
            r = r->next;
        }
        p = p->next;
    }
}
void loadData() {
    tentukanFolderData();
    string baris, id, nama, kategori, tanggal, status;
    string idPesanan, idMenu, idDetail;
    ifstream fileMenu((dataDir + "menu.txt").c_str());
    while (getline(fileMenu, baris)) {
        if (!baris.empty() && baris[baris.size() - 1] == '\r') baris.erase(baris.size() - 1);
        if (baris.empty()) continue;
        stringstream ss(baris);
        Menu* baru = new Menu;
        string hargaText, stokText;
        getline(ss, baru->idMenu, '|');
        getline(ss, baru->namaMenu, '|');
        getline(ss, baru->kategoriMenu, '|');
        getline(ss, hargaText, '|');
        getline(ss, stokText, '|');
        baru->hargaMenu = stof(hargaText);
        baru->stokMenu = stoi(stokText);
        baru->next = nullptr;
        if (firstMenu == nullptr) firstMenu = baru;
        else {
            Menu* tail = firstMenu;
            while (tail->next != nullptr) tail = tail->next;
            tail->next = baru;
        }
    }
    fileMenu.close();
    ifstream filePesanan((dataDir + "pesanan.txt").c_str());
    while (getline(filePesanan, baris)) {
        if (!baris.empty() && baris[baris.size() - 1] == '\r') baris.erase(baris.size() - 1);
        if (baris.empty()) continue;
        stringstream ss(baris);
        Pesanan* baru = new Pesanan;
        string totalText;
        getline(ss, baru->idPesanan, '|');
        getline(ss, baru->namaPelanggan, '|');
        getline(ss, baru->tanggalPesanan, '|');
        getline(ss, totalText, '|');
        getline(ss, baru->statusPesanan, '|');
        baru->totalPembayaran = totalText.empty() ? 0 : stof(totalText);
        baru->firstRelasi = nullptr;
        baru->next = nullptr;
        if (firstPesanan == nullptr) firstPesanan = baru;
        else {
            Pesanan* tail = firstPesanan;
            while (tail->next != nullptr) tail = tail->next;
            tail->next = baru;
        }
    }
    filePesanan.close();
    ifstream fileDetail((dataDir + "detail_pesanan.txt").c_str());
    while (getline(fileDetail, baris)) {
        if (!baris.empty() && baris[baris.size() - 1] == '\r') baris.erase(baris.size() - 1);
        if (baris.empty()) continue;
        stringstream ss(baris);
        string jumlahText, hargaText, subtotalText;
        getline(ss, idDetail, '|');
        getline(ss, idPesanan, '|');
        getline(ss, idMenu, '|');
        getline(ss, jumlahText, '|');
        getline(ss, hargaText, '|');
        getline(ss, subtotalText, '|');
        Pesanan* parent = findParent(idPesanan);
        Menu* child = findChild(idMenu);
        if (parent == nullptr || child == nullptr) continue;
        Relasi* baru = new Relasi;
        baru->idDetail = idDetail;
        baru->jumlahPesanan = stoi(jumlahText);
        baru->hargaSaatTransaksi = stof(hargaText);
        baru->subtotal = stof(subtotalText);
        baru->child = child;
        baru->next = nullptr;
        if (parent->firstRelasi == nullptr) parent->firstRelasi = baru;
        else {
            Relasi* tail = parent->firstRelasi;
            while (tail->next != nullptr) tail = tail->next;
            tail->next = baru;
        }
    }
    fileDetail.close();
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        updateTotal(p);
        p = p->next;
    }
}
void showParentData(Pesanan* parent) {
    cout << "\nID Pesanan       : " << parent->idPesanan;
    cout << "\nNama Pelanggan   : " << parent->namaPelanggan;
    cout << "\nTanggal Pesanan  : " << parent->tanggalPesanan;
    cout << "\nTotal Pembayaran : Rp "
         << fixed << setprecision(2) << parent->totalPembayaran;
    cout << "\nStatus Pesanan   : " << parent->statusPesanan;
}
void showChildData(Menu* child) {
    cout << "\nID Menu      : " << child->idMenu;
    cout << "\nNama Menu    : " << child->namaMenu;
    cout << "\nKategori     : " << child->kategoriMenu;
    cout << "\nHarga        : Rp "
         << fixed << setprecision(2) << child->hargaMenu;
    cout << "\nStok         : " << child->stokMenu;
}
void updateTotal(Pesanan* parent) {
    float total = 0;
    Relasi* current = parent->firstRelasi;
    while (current != nullptr) {
        total += current->subtotal;
        current = current->next;
    }
    parent->totalPembayaran = total;
}
int countRelation(Pesanan* parent) {
    int total = 0;
    Relasi* current = parent->firstRelasi;
    while (current != nullptr) {
        total++;
        current = current->next;
    }
    return total;
}
bool childHasRelation(Menu* child) {
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->child == child) {
                return true;
            }
            r = r->next;
        }
        p = p->next;
    }
    return false;
}
Pesanan* findParent(string id) {
    Pesanan* current = firstPesanan;
    while (current != nullptr) {
        if (current->idPesanan == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
Menu* findChild(string id) {
    Menu* current = firstMenu;
    while (current != nullptr) {
        if (current->idMenu == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}
Relasi* findRelation(string id) {
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->idDetail == id) {
                return r;
            }
            r = r->next;
        }
        p = p->next;
    }
    return nullptr;
}
void insertParent() {
    Pesanan* baru = new Pesanan;
    cout << "\n=== INSERT DATA PESANAN ===\n";
    cout << "ID Pesanan       : ";
    cin >> baru->idPesanan;
    if (findParent(baru->idPesanan) != nullptr) {
        cout << "ID Pesanan sudah digunakan!\n";
        delete baru;
        return;
    }
    cin.ignore(10000, '\n');
    cout << "Nama Pelanggan   : ";
    getline(cin, baru->namaPelanggan);
    cout << "Tanggal Pesanan  : ";
    getline(cin, baru->tanggalPesanan);
    cout << "Status Pesanan   : ";
    getline(cin, baru->statusPesanan);
    baru->totalPembayaran = 0;
    baru->firstRelasi = nullptr;
    baru->next = nullptr;
    if (firstPesanan == nullptr) {
        firstPesanan = baru;
    } else {
        Pesanan* current = firstPesanan;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = baru;
    }
    cout << "\nData pesanan berhasil ditambahkan!\n";
    saveData();
}
void insertChild() {
    Menu* baru = new Menu;
    cout << "\n=== INSERT DATA MENU ===\n";
    cout << "ID Menu      : ";
    cin >> baru->idMenu;
    if (findChild(baru->idMenu) != nullptr) {
        cout << "ID Menu sudah digunakan!\n";
        delete baru;
        return;
    }
    cin.ignore(10000, '\n');
    cout << "Nama Menu    : ";
    getline(cin, baru->namaMenu);
    cout << "Kategori     : ";
    getline(cin, baru->kategoriMenu);
    baru->hargaMenu = inputFloat("Harga        : ");
    baru->stokMenu = inputInt("Stok         : ");
    if (baru->hargaMenu < 0 || baru->stokMenu < 0) {
        cout << "Harga dan stok tidak boleh negatif!\n";
        delete baru;
        return;
    }
    baru->next = nullptr;
    if (firstMenu == nullptr) {
        firstMenu = baru;
    } else {
        Menu* current = firstMenu;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = baru;
    }
    cout << "\nData menu berhasil ditambahkan!\n";
    saveData();
}
void insertRelation() {
    string idPesanan, idMenu, idDetail;
    cout << "\n=== INSERT DETAIL PESANAN ===\n";
    cout << "ID Pesanan : ";
    cin >> idPesanan;
    Pesanan* parent = findParent(idPesanan);
    if (parent == nullptr) {
        cout << "Data pesanan tidak ditemukan!\n";
        return;
    }
    cout << "ID Menu    : ";
    cin >> idMenu;
    Menu* child = findChild(idMenu);
    if (child == nullptr) {
        cout << "Data menu tidak ditemukan!\n";
        return;
    }
    if (parentHasChild(parent, child)) {
        cout << "Menu tersebut sudah ada pada pesanan ini!\n";
        cout << "Gunakan menu Mengubah Detail Pesanan untuk mengganti menu,\n";
        cout << "atau hapus detail yang lama terlebih dahulu.\n";
        return;
    }
    int jumlah = inputInt("Jumlah     : ");
    if (jumlah <= 0) {
        cout << "Jumlah harus lebih dari 0!\n";
        return;
    }
    if (child->stokMenu < jumlah) {
        cout << "Stok menu tidak mencukupi!\n";
        return;
    }
    cout << "ID Detail  : ";
    cin >> idDetail;
    if (findRelation(idDetail) != nullptr) {
        cout << "ID Detail sudah digunakan!\n";
        return;
    }
    Relasi* baru = new Relasi;
    baru->idDetail = idDetail;
    baru->jumlahPesanan = jumlah;
    baru->hargaSaatTransaksi = child->hargaMenu;
    baru->subtotal = jumlah * child->hargaMenu;
    baru->child = child;
    baru->next = nullptr;
    if (parent->firstRelasi == nullptr) {
        parent->firstRelasi = baru;
    } else {
        Relasi* current = parent->firstRelasi;
        while (current->next != nullptr) {
            current = current->next;
        }
        current->next = baru;
    }
    child->stokMenu -= jumlah;
    updateTotal(parent);
    cout << "\nRelasi berhasil ditambahkan!\n";
    cout << "Subtotal : Rp " << baru->subtotal << endl;
    saveData();
}
void deleteParent() {
    string id;
    cout << "\nID Pesanan yang dihapus: ";
    cin >> id;
    Pesanan* current = firstPesanan;
    Pesanan* previous = nullptr;
    while (current != nullptr && current->idPesanan != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        cout << "Data pesanan tidak ditemukan!\n";
        return;
    }
    Relasi* r = current->firstRelasi;
    while (r != nullptr) {
        Relasi* hapus = r;
        r = r->next;
        if (hapus->child != nullptr) {
            hapus->child->stokMenu += hapus->jumlahPesanan;
        }
        delete hapus;
    }
    if (previous == nullptr) {
        firstPesanan = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;
    cout << "Data pesanan dan seluruh relasinya berhasil dihapus!\n";
    saveData();
}
void deleteChild() {
    string id;
    cout << "\nID Menu yang dihapus: ";
    cin >> id;
    Menu* current = firstMenu;
    Menu* previous = nullptr;
    while (current != nullptr && current->idMenu != id) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        cout << "Data menu tidak ditemukan!\n";
        return;
    }
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        Relasi* prevR = nullptr;
        while (r != nullptr) {
            if (r->child == current) {
                Relasi* hapus = r;
                if (prevR == nullptr) {
                    p->firstRelasi = r->next;
                } else {
                    prevR->next = r->next;
                }
                r = r->next;
                delete hapus;
                updateTotal(p);
            } else {
                prevR = r;
                r = r->next;
            }
        }
        p = p->next;
    }
    if (previous == nullptr) {
        firstMenu = current->next;
    } else {
        previous->next = current->next;
    }
    delete current;
    cout << "Data menu dan seluruh relasinya berhasil dihapus!\n";
    saveData();
}
void deleteRelation() {
    string id;
    cout << "\nID Detail yang dihapus: ";
    cin >> id;
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* current = p->firstRelasi;
        Relasi* previous = nullptr;
        while (current != nullptr) {
            if (current->idDetail == id) {
                if (current->child != nullptr) {
                    current->child->stokMenu += current->jumlahPesanan;
                }
                if (previous == nullptr) {
                    p->firstRelasi = current->next;
                } else {
                    previous->next = current->next;
                }
                delete current;
                updateTotal(p);
                cout << "Relasi berhasil dihapus!\n";
                saveData();
                return;
            }
            previous = current;
            current = current->next;
        }
        p = p->next;
    }
    cout << "Data relasi tidak ditemukan!\n";
}
void findParentMenu() {
    string id;
    cout << "\nID Pesanan yang dicari: ";
    cin >> id;
    Pesanan* p = findParent(id);
    if (p == nullptr) {
        cout << "Data pesanan tidak ditemukan!\n";
    } else {
        showParentData(p);
        cout << endl;
    }
}
void findChildMenu() {
    string id;
    cout << "\nID Menu yang dicari: ";
    cin >> id;
    Menu* c = findChild(id);
    if (c == nullptr) {
        cout << "Data menu tidak ditemukan!\n";
    } else {
        showChildData(c);
        cout << endl;
    }
}
void findRelationMenu() {
    string id;
    cout << "\nID Detail yang dicari: ";
    cin >> id;
    Relasi* r = findRelation(id);
    if (r == nullptr) {
        cout << "Data relasi tidak ditemukan!\n";
    } else {
        cout << "\nID Detail            : " << r->idDetail;
        cout << "\nNama Menu            : " << r->child->namaMenu;
        cout << "\nJumlah Pesanan       : " << r->jumlahPesanan;
        cout << "\nHarga Saat Transaksi : Rp " << r->hargaSaatTransaksi;
        cout << "\nSubtotal             : Rp " << r->subtotal << endl;
    }
}
void showAllParent() {
    cout << "\n========== DATA SEMUA PESANAN ==========\n";
    Pesanan* p = firstPesanan;
    if (p == nullptr) {
        cout << "List pesanan masih kosong!\n";
        return;
    }
    while (p != nullptr) {
        showParentData(p);
        cout << "\n----------------------------------------\n";
        p = p->next;
    }
}
void showAllChild() {
    int pilihanKategori;
    string kategoriDipilih;
    cout << "\n========== TAMPILKAN MENU ==========\n";
    cout << "1. Tampilkan Semua Kategori\n";
    cout << "2. Tampilkan Menu Makanan\n";
    cout << "3. Tampilkan Menu Minuman\n";
    cout << "4. Tampilkan Menu Snack\n";
    cout << "0. Kembali\n";
    pilihanKategori = inputInt("Pilih kategori: ");
    if (pilihanKategori == 0) {
        return;
    } else if (pilihanKategori == 2) {
        kategoriDipilih = "Makanan";
    } else if (pilihanKategori == 3) {
        kategoriDipilih = "Minuman";
    } else if (pilihanKategori == 4) {
        kategoriDipilih = "Snack";
    } else if (pilihanKategori != 1) {
        cout << "Pilihan kategori tidak valid!\n";
        return;
    }
    Menu* c = firstMenu;
    bool ditemukan = false;
    if (firstMenu == nullptr) {
        cout << "List menu masih kosong!\n";
        return;
    }
    if (pilihanKategori == 1) {
        cout << "\n========== SEMUA MENU ==========\n";
    } else {
        cout << "\n========== MENU " << kategoriDipilih << " ==========\n";
    }
    while (c != nullptr) {
        if (pilihanKategori == 1 || c->kategoriMenu == kategoriDipilih) {
            showChildData(c);
            cout << "\n-------------------------------------\n";
            ditemukan = true;
        }
        c = c->next;
    }
    if (!ditemukan) {
        cout << "Belum ada menu dalam kategori tersebut.\n";
    }
}
void showChildFromParent() {
    string id;
    cout << "\nID Pesanan: ";
    cin >> id;
    Pesanan* p = findParent(id);
    if (p == nullptr) {
        cout << "Data pesanan tidak ditemukan!\n";
        return;
    }
    cout << "\nMenu dalam pesanan " << p->idPesanan << ":\n";
    Relasi* r = p->firstRelasi;
    if (r == nullptr) {
        cout << "Pesanan belum memiliki menu!\n";
        return;
    }
    while (r != nullptr) {
        cout << "\nID Detail       : " << r->idDetail;
        cout << "\nNama Menu       : " << r->child->namaMenu;
        cout << "\nJumlah          : " << r->jumlahPesanan;
        cout << "\nHarga Transaksi : Rp " << r->hargaSaatTransaksi;
        cout << "\nSubtotal        : Rp " << r->subtotal;
        cout << "\n-----------------------------\n";
        r = r->next;
    }
}
void showAllParentWithChild() {
    Pesanan* p = firstPesanan;
    if (p == nullptr) {
        cout << "List pesanan masih kosong!\n";
        return;
    }
    while (p != nullptr) {
        cout << "\n================================\n";
        showParentData(p);
        cout << "\n\nMenu yang dipesan:\n";
        Relasi* r = p->firstRelasi;
        if (r == nullptr) {
            cout << "Belum ada menu.\n";
        }
        while (r != nullptr) {
            cout << "- " << r->child->namaMenu
                 << " | Jumlah: " << r->jumlahPesanan
                 << " | Subtotal: Rp " << r->subtotal << endl;
            r = r->next;
        }
        p = p->next;
    }
}
void showAllChildWithParent() {
    Menu* c = firstMenu;
    if (c == nullptr) {
        cout << "List menu masih kosong!\n";
        return;
    }
    while (c != nullptr) {
        cout << "\n================================\n";
        showChildData(c);
        cout << "\nDipesan oleh:\n";
        bool ditemukan = false;
        Pesanan* p = firstPesanan;
        while (p != nullptr) {
            Relasi* r = p->firstRelasi;
            while (r != nullptr) {
                if (r->child == c) {
                    cout << "- " << p->idPesanan
                         << " | " << p->namaPelanggan
                         << " | Jumlah: " << r->jumlahPesanan << endl;
                    ditemukan = true;
                }
                r = r->next;
            }
            p = p->next;
        }
        if (!ditemukan) {
            cout << "Belum memiliki relasi pesanan.\n";
        }
        c = c->next;
    }
}
void showParentFromChild() {
    string id;
    cout << "\nID Menu: ";
    cin >> id;
    Menu* c = findChild(id);
    if (c == nullptr) {
        cout << "Data menu tidak ditemukan!\n";
        return;
    }
    cout << "\nPesanan yang memiliki menu " << c->namaMenu << ":\n";
    bool ditemukan = false;
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->child == c) {
                showParentData(p);
                cout << "\n-----------------------------\n";
                ditemukan = true;
            }
            r = r->next;
        }
        p = p->next;
    }
    if (!ditemukan) {
        cout << "Belum ada pesanan yang menggunakan menu ini.\n";
    }
}
void countRelationPerParent() {
    Pesanan* p = firstPesanan;
    if (p == nullptr) {
        cout << "List pesanan masih kosong!\n";
        return;
    }
    while (p != nullptr) {
        cout << "\nID Pesanan   : " << p->idPesanan;
        cout << "\nPelanggan    : " << p->namaPelanggan;
        cout << "\nJumlah Relasi: " << countRelation(p);
        cout << "\n-----------------------------\n";
        p = p->next;
    }
}
void countRelationOfChild() {
    string id;
    cout << "\nID Menu: ";
    cin >> id;
    Menu* c = findChild(id);
    if (c == nullptr) {
        cout << "Data menu tidak ditemukan!\n";
        return;
    }
    int total = 0;
    Pesanan* p = firstPesanan;
    while (p != nullptr) {
        Relasi* r = p->firstRelasi;
        while (r != nullptr) {
            if (r->child == c) {
                total++;
            }
            r = r->next;
        }
        p = p->next;
    }
    cout << "Nama Menu     : " << c->namaMenu << endl;
    cout << "Jumlah Relasi : " << total << endl;
}
void countChildWithoutRelation() {
    int total = 0;
    Menu* c = firstMenu;
    while (c != nullptr) {
        if (!childHasRelation(c)) {
            total++;
            cout << "- " << c->idMenu << " | " << c->namaMenu << endl;
        }
        c = c->next;
    }
    cout << "\nJumlah menu tanpa relasi: " << total << endl;
}
void editRelation() {
    string idPesanan, idDetail, idMenuBaru;
    cout << "\nID Pesanan: ";
    cin >> idPesanan;
    Pesanan* p = findParent(idPesanan);
    if (p == nullptr) {
        cout << "Data pesanan tidak ditemukan!\n";
        return;
    }
    cout << "ID Detail: ";
    cin >> idDetail;
    Relasi* r = p->firstRelasi;
    while (r != nullptr && r->idDetail != idDetail) {
        r = r->next;
    }
    if (r == nullptr) {
        cout << "Relasi tidak ditemukan pada pesanan tersebut!\n";
        return;
    }
    cout << "ID Menu Baru: ";
    cin >> idMenuBaru;
    Menu* menuBaru = findChild(idMenuBaru);
    if (menuBaru == nullptr) {
        cout << "Menu baru tidak ditemukan!\n";
        return;
    }
    Menu* menuLama = r->child;
    if (menuLama == menuBaru) {
        cout << "Menu tersebut sudah digunakan pada relasi ini!\n";
        return;
    }
    if (parentHasChild(p, menuBaru)) {
        cout << "Menu tersebut sudah ada pada detail lain di pesanan ini!\n";
        return;
    }
    if (menuBaru->stokMenu < r->jumlahPesanan) {
        cout << "Stok menu baru tidak mencukupi!\n";
        return;
    }
    menuLama->stokMenu += r->jumlahPesanan;
    menuBaru->stokMenu -= r->jumlahPesanan;
    r->child = menuBaru;
    r->hargaSaatTransaksi = menuBaru->hargaMenu;
    r->subtotal = r->jumlahPesanan * r->hargaSaatTransaksi;
    updateTotal(p);
    cout << "Relasi berhasil diperbarui!\n";
    cout << "Menu baru: " << menuBaru->namaMenu << endl;
    saveData();
}
