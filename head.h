#ifndef HEAD_H_INCLUDED
#define HEAD_H_INCLUDED
#include <iostream>
using namespace std;

// Konstanta
const int Max_Menu = 5;
const int JUMLAH_NAMA = 50;
const int MAKS_PORSI = 5;  

// ADT
struct Topping {
    string namaTopping;
    int jumlah;
};

struct Pesanan {
    int idPesanan;
    string namaPelanggan;
    string status;
};

struct Lapisan {
    string namaLapisan;
};

struct Riwayat {
    int sesiKe;
    string namaKoki;
    string namaLevel;
    int dilayani;
    int totalPelanggan;
    int rataSkor;
    int totalBintang;
    string status;
};

typedef struct elmTopping *adrTopping;
typedef struct elmPesanan *adrPesanan;
typedef struct elmLapisan *adrLapisan;
typedef struct elmRiwayat *adrRiwayat;

struct elmTopping {
    Topping info;
    adrTopping next;
};

struct elmPesanan {
    Pesanan info;
    adrTopping firstTopping;
    adrPesanan next;
};

struct elmLapisan {
    Lapisan info;
    adrLapisan next;
};

struct QueuePesanan {
    adrPesanan head;
    adrPesanan tail;
};

struct StackPizza {
    adrLapisan top;
};

struct Level {
    string nama;
    int antreanAwal;
    int totalPelanggan;
    int minJenis, maksJenis;
    int maksPorsi;
    int jatahUndo;
    int skorLulus;
    int modeCek; 
};

struct Pengacak {
    int benih;
    string daftarNama[JUMLAH_NAMA];
    int sisaNama;
};

struct elmRiwayat {
    Riwayat info;
    adrRiwayat next;
};

struct ListRiwayat {
    adrRiwayat first;
};

const string MENU_TOPPING[Max_Menu] = {"Pepperoni", "Jamur", "Sosis", "Keju", "Paprika"};
const string NAMA_PELANGGAN[JUMLAH_NAMA] = {
    "Adi", "Agus", "Aisyah", "Andi", "Haziq", "Bintang", "Ayu", "Asep",
    "Bayu", "Budi", "Cahya", "Citra", "Dani", "Dewi", "Dimas", "Dinda",
    "Eka", "Fajar", "Farhan", "Fitri", "Galih", "Gita", "Hana", "Hendra",
    "Indah", "Nihat", "Joko", "Kevin", "Laras", "Lina", "Maya", "Mega",
    "Nadia", "Nanda", "Feyed", "Putra", "Putri", "Rani", "Reza", "Rizky",
    "Sari", "Sinta", "Tari", "Taufik", "Tika", "Vina", "Wahyu", "Wulan",
    "Yoga", "Yusuf"};

const Level DAFTAR_LEVEL[3] = {
    {"Easy", 2, 3, 1, 1, 1, -1, 50, 2},
    {"Medium", 3, 5, 1, 2, 2, 3, 70, 1},
    {"Hard", 5, 8, 2, 4, 3, 1, 90, 0}};

// Multi Linked List
adrPesanan alokasiPesanan(int id, string nama);
adrTopping alokasiTopping(string nama, int jumlah);
adrTopping searchTopping(adrPesanan P, string nama);
void insertTopping(adrPesanan P, string nama, int jumlah);
bool deleteTopping(adrPesanan P, string nama);
void tampilTopping(adrPesanan P);
void tampilTiket(adrPesanan P);

// Queue
void createQueue(QueuePesanan &Q);
bool isEmpty(QueuePesanan Q);
void enqueue(QueuePesanan &Q, adrPesanan P);
adrPesanan dequeue(QueuePesanan &Q);
adrPesanan searchPesanan(QueuePesanan Q, int id);
void tampilAntrean(QueuePesanan Q);

// Stack
void createStack(StackPizza &S);
bool isEmpty(StackPizza S);
void push(StackPizza &S, string lapisan);
bool pop(StackPizza &S, string &lapisan);
string peek(StackPizza S);
int hitungLapisan(StackPizza S, string nama);
int ukuranStack(StackPizza S);
void tampilStack(StackPizza S);
void kosongkanStack(StackPizza &S);

// Riwayat
void createListRiwayat(ListRiwayat &L);
void insertRiwayat(ListRiwayat &L, Riwayat data);
adrRiwayat searchRiwayat(ListRiwayat L, int sesiKe);
bool deleteRiwayat(ListRiwayat &L, int sesiKe);
void tampilBarisRiwayat(adrRiwayat P);
void tampilRiwayat(ListRiwayat L);
void tampilRiwayatKoki(ListRiwayat L, string namaKoki);
int menuAkhirSesi(ListRiwayat &L);  

// Helper function
int bacaAngka(string pesan, int minimal, int maksimal);
string pilihTopping();
void createPengacak(Pengacak &R);
void acakUlang(Pengacak &R, string namaKoki, int sesiKe);
int acak(Pengacak &R, int batas);
string namaAcak(Pengacak &R);

// Function program menu
void mintaTopping(adrPesanan P, string nama);
void generatePesanan(QueuePesanan &Q, int &idTerakhir, Level level, Pengacak &R);
void prosesPesanan(QueuePesanan &Q, adrPesanan &aktif);
void tambahLapisanPizza(StackPizza &S);
void undoLapisanPizza(StackPizza &S);
int cekKecocokanPizza(adrPesanan P, StackPizza S, bool tampil);
int sajikanPizza(adrPesanan &aktif, StackPizza &S, int modeCek);
int bintangPelanggan(int skor);
string reaksiPelanggan(int bintang);
void tampilBintang(int bintang);
void tampilRataBintang(int totalBintang, int dilayani);
adrPesanan pilihPesanan(QueuePesanan Q, adrPesanan aktif);
void menuTopping(QueuePesanan Q, adrPesanan aktif);

#endif // HEAD_H_INCLUDED