#ifndef MLL_H
#define MLL_H

#include <string>
using namespace std;

// Forward declaration
struct Menu;
struct Relasi;

// Parent: List Pesanan
struct Pesanan {
    string idPesanan;
    string namaPelanggan;
    string tanggalPesanan;
    float totalPembayaran;
    string statusPesanan;

    Relasi* firstRelasi;
    Pesanan* next;
};

// Child: List Menu
struct Menu {
    string idMenu;
    string namaMenu;
    string kategoriMenu;
    float hargaMenu;
    int stokMenu;

    Menu* next;
};

// Relation: Detail Pesanan yang berada pada setiap Parent
struct Relasi {
    string idDetail;
    int jumlahPesanan;
    float hargaSaatTransaksi;
    float subtotal;

    Menu* child;
    Relasi* next;
};

// Pointer awal list
extern Pesanan* firstPesanan;
extern Menu* firstMenu;

// Penyimpanan data lokal
void loadData();
void saveData();

// Insert
void insertParent();
void insertChild();
void insertRelation();

// Delete
void deleteParent();
void deleteChild();
void deleteRelation();

// Find
Pesanan* findParent(string id);
Menu* findChild(string id);
Relasi* findRelation(string id);
void findParentMenu();
void findChildMenu();
void findRelationMenu();

// Show
void showAllParent();
void showAllChild();
void showChildFromParent();
void showAllParentWithChild();
void showAllChildWithParent();
void showParentFromChild();

// Count
void countRelationPerParent();
void countRelationOfChild();
void countChildWithoutRelation();

// Edit
void editRelation();

// Helper input (mencegah program looping saat input bukan angka)
bool bacaInt(int &nilai);
bool bacaFloat(float &nilai);
int inputInt(const string &label);
float inputFloat(const string &label);

// Helper
bool parentHasChild(Pesanan* parent, Menu* child);
void updateTotal(Pesanan* parent);
int countRelation(Pesanan* parent);
bool childHasRelation(Menu* child);
void showParentData(Pesanan* parent);
void showChildData(Menu* child);

#endif
