#include "head.h"

// Multi Linked list
adrPesanan alokasiPesanan(int id, string nama) {
    adrPesanan P = new elmPesanan;
    P->info.idPesanan = id;
    P->info.namaPelanggan = nama;
    P->info.status = "menunggu";
    P->firstTopping = nullptr;
    P->next = nullptr;
    return P;
}

adrTopping alokasiTopping(string nama, int jumlah) {
    adrTopping C = new elmTopping;
    C->info.namaTopping = nama;
    C->info.jumlah = jumlah;
    C->next = nullptr;
    return C;
}

adrTopping searchTopping(adrPesanan P, string nama) {
    adrTopping C = P->firstTopping;
    while (C != nullptr && C->info.namaTopping != nama) {
        C = C->next;
    }
    return C;
}

void insertTopping(adrPesanan P, string nama, int jumlah) {
    adrTopping ada = searchTopping(P, nama);
    if (ada != nullptr) {
        ada->info.jumlah += jumlah;
        return;
    }
    adrTopping C = alokasiTopping(nama, jumlah);
    if (P->firstTopping == nullptr) {
        P->firstTopping = C;
    } else {
        adrTopping Q = P->firstTopping;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = C;
    }
}

bool deleteTopping(adrPesanan P, string nama) {
    adrTopping C = P->firstTopping;
    adrTopping prec = nullptr;
    while (C != nullptr && C->info.namaTopping != nama) {
        prec = C;
        C = C->next;
    }
    if (C == nullptr) {
        return false;
    }
    if (prec == nullptr) {
        P->firstTopping = C->next;
    } else {
        prec->next = C->next;
    }
    delete C;
    return true;
}

void tampilTopping(adrPesanan P) {
    adrTopping C = P->firstTopping;
    if (C == nullptr) {
        cout << "    (tidak ada topping)\n";
        return;
    }
    while (C != nullptr) {
        cout << "    - " << C->info.namaTopping << " x" << C->info.jumlah << "\n";
        C = C->next;
    }
}

void tampilTiket(adrPesanan P) {
    if (P == nullptr) return;
    cout << "  [#" << P->info.idPesanan << "] " << P->info.namaPelanggan
         << " (" << P->info.status << ")\n";
    tampilTopping(P);
}
// Stack
void createStack(StackPizza &S) {
    S.top = nullptr;
}

bool isEmpty(StackPizza S) {
    return S.top == nullptr;
}

void push(StackPizza &S, string lapisan) {
    adrLapisan P = new elmLapisan;
    P->info.namaLapisan = lapisan;
    P->next = S.top;
    S.top = P;
}

bool pop(StackPizza &S, string &lapisan) {
    if (isEmpty(S)) {
        return false;
    }
    adrLapisan P = S.top;
    S.top = P->next;
    lapisan = P->info.namaLapisan;
    delete P;
    return true;
}

string peek(StackPizza S) {
    if (isEmpty(S)) {
        return "(kosong)";
    } else {
        return S.top->info.namaLapisan;
    }
}

int hitungLapisan(StackPizza S, string nama) {
    int n = 0;
    for (adrLapisan P = S.top; P != nullptr; P = P->next) {
        if (P->info.namaLapisan == nama) n++;
    }
    return n;
}

int ukuranStack(StackPizza S) {
    int n = 0;
    for (adrLapisan P = S.top; P != nullptr; P = P->next) n++;
    return n;
}

void tampilStack(StackPizza S) {
    cout << "\n  Tumpukan Pizza (atas -> bawah):\n";
    if (isEmpty(S)) {
        cout << "    (kosong)\n";
        return;
    }
    for (adrLapisan P = S.top; P != nullptr; P = P->next) {
        cout << "    [ " << P->info.namaLapisan << " ]";
        if (P == S.top) {
            cout << " <- top";
        }
        cout << "\n";
    }
    cout << "   - - - - - - - -\n";
}

void kosongkanStack(StackPizza &S) {
    string buang;
    while (pop(S, buang)) {
    }
}

// Queue
void createQueue(QueuePesanan &Q) {
    Q.head = nullptr;
    Q.tail = nullptr;
}

bool isEmpty(QueuePesanan Q) {
    return Q.head == nullptr;
}

void enqueue(QueuePesanan &Q, adrPesanan P) {
    if (isEmpty(Q)) {
        Q.head = P;
        Q.tail = P;
    } else {
        Q.tail->next = P;
        Q.tail = P;
    }
}

adrPesanan dequeue(QueuePesanan &Q) {
    if (isEmpty(Q)) {
        return nullptr;
    }
    adrPesanan P = Q.head;
    Q.head = P->next;
    if (Q.head == nullptr) {
        Q.tail = nullptr;
    }
    P->next = nullptr;
    return P;
}

adrPesanan searchPesanan(QueuePesanan Q, int id) {
    adrPesanan P = Q.head;
    while (P != nullptr && P->info.idPesanan != id) {
        P = P->next;
    }
    return P;
}

void tampilAntrean(QueuePesanan Q) {
    cout << "\n- - - - - ANTREAN (depan -> belakang) - - - - -\n";
    if (isEmpty(Q)) {
        cout << "  Antrean kosong.\n";
    }
    for (adrPesanan P = Q.head; P != nullptr; P = P->next) {
        tampilTiket(P);
    }
}

// List Riwayat Permainan
void createListRiwayat(ListRiwayat &L) {
    L.first = nullptr;
}

void insertRiwayat(ListRiwayat &L, Riwayat data) {
    adrRiwayat P = new elmRiwayat;
    P->info = data;
    P->next = nullptr;

    if (L.first == nullptr) {
        L.first = P;
    } else {
        adrRiwayat Q = L.first;
        while (Q->next != nullptr) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrRiwayat searchRiwayat(ListRiwayat L, int sesiKe) {
    adrRiwayat P = L.first;
    while (P != nullptr && P->info.sesiKe != sesiKe) {
        P = P->next;
    }
    return P;
}

void tampilBarisRiwayat(adrRiwayat P) {
    cout << "  Sesi #" << P->info.sesiKe
         << " | Koki: " << P->info.namaKoki
         << " | Mode: " << P->info.namaLevel
         << " | Dilayani: " << P->info.dilayani << "/" << P->info.totalPelanggan
         << " | Skor: " << P->info.rataSkor << "%";
    cout << " | Kepuasan: ";
    tampilRataBintang(P->info.totalBintang, P->info.dilayani);
    cout << " | Status: " << P->info.status << "\n";
}

void tampilRiwayat(ListRiwayat L) {
    cout << "\n- - - - - RIWAYAT PERMAINAN - - - - -\n";
    if (L.first == nullptr) {
        cout << "  Belum ada riwayat permainan.\n";
        return;
    }
    adrRiwayat P = L.first;
    while (P != nullptr) {
        tampilBarisRiwayat(P);
        P = P->next;
    }
}

bool deleteRiwayat(ListRiwayat &L, int sesiKe) {
    adrRiwayat P = L.first;
    adrRiwayat prec = NULL;
    while (P != NULL && P->info.sesiKe != sesiKe) {
        prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    if (prec == NULL) {
        L.first = P->next;
    } else {
        prec->next = P->next;
    }
    delete P;
    return true;
}

void tampilRiwayatKoki(ListRiwayat L, string namaKoki) {
    cout << "\n- - - - - RIWAYAT KOKI " << namaKoki << " - - - - -\n";
    int ketemu = 0;
    adrRiwayat P = L.first;
    while (P != nullptr) {
        if (P->info.namaKoki == namaKoki) {
            tampilBarisRiwayat(P);
            ketemu++;
        }
        P = P->next;
    }
    if (ketemu == 0) {
        cout << "  Tidak ada riwayat untuk koki tersebut.\n";
    }
}

int menuAkhirSesi(ListRiwayat &L) {
    int pilih;
    do {
        cout << "\n- - - - - MENU SETELAH SESI - - - - -\n"
                " 1. Main lagi\n"
                " 2. Lihat semua riwayat\n"
                " 3. Cari riwayat berdasarkan koki\n"
                " 4. Hapus riwayat sesi\n"
                " 0. Keluar\n";
        pilih = bacaAngka("Pilih: ", 0, 4);
        if (pilih == 2) {
            tampilRiwayat(L);
        } else if (pilih == 3) {
            string nama;
            cout << "Nama koki: ";
            cin >> nama;
            tampilRiwayatKoki(L, nama);
        } else if (pilih == 4) {
            if (L.first == nullptr) {
                cout << "Belum ada riwayat.\n";
            } else {
                int sesi = bacaAngka("Nomor sesi yang dihapus: ", 1, 999999);
                if (deleteRiwayat(L, sesi)) {
                    cout << "Riwayat sesi #" << sesi << " dihapus.\n";
                } else {
                    cout << "Sesi #" << sesi << " tidak ditemukan.\n";
                }
            }
        }
    } while (pilih != 0 && pilih != 1);
    return pilih;
}

// Helper function
int bacaAngka(string pesan, int minimal, int maksimal) {
    int n;
    cout << pesan;
    cin >> n;
    while (n < minimal || n > maksimal) {
        cout << "  Masukkan angka " << minimal << " - " << maksimal << ".\n";
        cout << pesan;
        cin >> n;
    }
    return n;
}

string pilihTopping() {
    for (int i = 0; i < Max_Menu; i++) {
        cout << "  " << i + 1 << ". " << MENU_TOPPING[i] << "\n";
    }
    return MENU_TOPPING[bacaAngka("Pilih topping: ", 1, Max_Menu) - 1];
}

void createPengacak(Pengacak &R) {
    R.benih = 1;
    for (int i = 0; i < JUMLAH_NAMA; i++) {
        R.daftarNama[i] = NAMA_PELANGGAN[i];
    }
    R.sisaNama = JUMLAH_NAMA;
}

void acakUlang(Pengacak &R, string namaKoki, int sesiKe) {
    int nilaiNama = 0;
    for (int i = 0; i < (int)namaKoki.length(); i++) {
        int huruf = namaKoki[i];
        if (huruf < 0) huruf = -huruf;
        nilaiNama = (nilaiNama * 31 + huruf) % 65536;
    }
    R.benih = (R.benih * 37 + nilaiNama + sesiKe * 97) % 65536;
    R.sisaNama = JUMLAH_NAMA;
}

int acak(Pengacak &R, int batas) {
    if (batas <= 0) return 0;
    R.benih = (R.benih * 25173 + 13849) % 65536;
    return R.benih * batas / 65536;
}

string namaAcak(Pengacak &R) {
    if (R.sisaNama == 0) R.sisaNama = JUMLAH_NAMA;
    int i = acak(R, R.sisaNama);
    string nama = R.daftarNama[i];
    R.sisaNama--;
    R.daftarNama[i] = R.daftarNama[R.sisaNama];
    R.daftarNama[R.sisaNama] = nama;
    return nama;
}

// Function Menu Subprogram
void mintaTopping(adrPesanan P, string nama) {
    adrTopping C = searchTopping(P, nama);
    int jumlahSekarang = 0;
    if (C != nullptr) {
        jumlahSekarang = C->info.jumlah;
    }

    int sisa = MAKS_PORSI - jumlahSekarang;
    if (sisa <= 0) {
        cout << nama << " sudah maksimal (" << MAKS_PORSI << " porsi).\n";
        return;
    }
    cout << "Jumlah porsi yang boleh ditambah: 1 - " << sisa << "\n";
    insertTopping(P, nama, bacaAngka("Jumlah porsi: ", 1, sisa));
}

void generatePesanan(QueuePesanan &Q, int &idTerakhir, Level level, Pengacak &R) {
    if (idTerakhir >= level.totalPelanggan) {
        cout << "Tidak ada pelanggan lagi untuk shift ini.\n";
        return;
    }
    adrPesanan P = alokasiPesanan(++idTerakhir, namaAcak(R));
    int banyak = level.minJenis + acak(R, level.maksJenis - level.minJenis + 1);
    int mulai = acak(R, Max_Menu);
    for (int i = 0; i < banyak; i++) {
        insertTopping(P, MENU_TOPPING[(mulai + i) % Max_Menu], acak(R, level.maksPorsi) + 1);
    }
    enqueue(Q, P);
    cout << "\n>> Pelanggan baru datang:\n";
    tampilTiket(P);
}

void prosesPesanan(QueuePesanan &Q, adrPesanan &aktif) {
    if (aktif != nullptr) {
        cout << "Selesaikan dulu pesanan #" << aktif->info.idPesanan << "!\n";
        return;
    }
    if (isEmpty(Q)) {
        cout << "Antrean kosong.\n";
        return;
    }
    aktif = dequeue(Q);
    aktif->info.status = "diproses";
    cout << "Memproses pesanan #" << aktif->info.idPesanan
         << " (" << aktif->info.namaPelanggan << ").\n";
}

void tambahLapisanPizza(StackPizza &S) {
    if (isEmpty(S)) {
        push(S, "Adonan");
        cout << ">> Meletakkan Adonan...\n";
    }
    if (peek(S) == "Adonan") {
        push(S, "Saus");
        cout << ">> Mengoleskan Saus...\n";
    }

    string top = pilihTopping();
    push(S, top);
    cout << ">> Menambahkan topping: " << top << "\n";

    tampilStack(S);
}

void undoLapisanPizza(StackPizza &S) {
    string buang;
    if (pop(S, buang)) {
        cout << "Menghapus lapisan teratas: " << buang << "\n";
        tampilStack(S);
    } else {
        cout << "Pizza masih kosong, tidak ada yang bisa di-undo.\n";
    }
}

adrPesanan pilihPesanan(QueuePesanan Q, adrPesanan aktif) {
    if (aktif == nullptr && isEmpty(Q)) {
        cout << "Tidak ada pesanan aktif maupun di antrean.\n";
        return nullptr;
    }
    int id = bacaAngka("Masukkan ID pesanan: ", 1, 999999);
    if (aktif != nullptr && aktif->info.idPesanan == id) {
        return aktif;
    }
    adrPesanan P = searchPesanan(Q, id);
    if (P == nullptr) {
        cout << "Pesanan #" << id << " tidak ditemukan.\n";
    }
    return P;
}

void menuTopping(QueuePesanan Q, adrPesanan aktif) {
    adrPesanan P = pilihPesanan(Q, aktif);
    if (P == nullptr) return;

    tampilTiket(P);
    if (P->info.status == "diproses") {
        cout << "Pesanan sedang dikerjakan, topping tidak bisa diubah lagi.\n";
        return;
    }
    cout << "1. Tambah topping\n2. Hapus topping\n0. Batal\n";
    int aksi = bacaAngka("Pilih aksi: ", 0, 2);
    if (aksi == 0) return;

    string nama = pilihTopping();
    if (aksi == 1) {
        mintaTopping(P, nama);
    } else if (aksi == 2) {
        if (deleteTopping(P, nama)) {
            cout << nama << " berhasil dihapus dari pesanan.\n";
        } else {
            cout << nama << " tidak ada di pesanan ini.\n";
        }
    }
    tampilTiket(P);
}

int bintangPelanggan(int skor) {
    if (skor == 100) return 5;
    if (skor >= 80) return 4;
    if (skor >= 60) return 3;
    if (skor >= 30) return 2;
    return 1;
}

string reaksiPelanggan(int bintang) {
    if (bintang == 5) return "Pelanggan sangat puas!";
    if (bintang == 4) return "Pelanggan puas.";
    if (bintang == 3) return "Pelanggan biasa saja.";
    if (bintang == 2) return "Pelanggan kecewa.";
    return "Pelanggan marah!";
}

void tampilBintang(int bintang) {
    cout << "[";
    for (int i = 0; i < 5; i++) {
        if (i < bintang) cout << "*";
        else cout << "-";
    }
    cout << "] " << bintang << "/5";
}

void tampilRataBintang(int totalBintang, int dilayani) {
    if (dilayani == 0) {
        cout << "-";
        return;
    }
    int x10 = totalBintang * 10 / dilayani;
    cout << x10 / 10 << "." << x10 % 10 << "/5";
}

// Skor = (porsi benar - porsi berlebih/salah) / total porsi diminta
int cekKecocokanPizza(adrPesanan P, StackPizza S, bool tampil) {
    bool adaAdonan = hitungLapisan(S, "Adonan") > 0;
    bool adaSaus = hitungLapisan(S, "Saus") > 0;

    if (tampil) {
        cout << "\n- - - - - CEK KECOCOKAN - - - - -\n";
        cout << "  Adonan: " << (adaAdonan ? "[OK]" : "[BELUM ADA]") << "\n";
        cout << "  Saus  : " << (adaSaus ? "[OK]" : "[BELUM ADA]") << "\n";
    }

    int totalDiminta = 0;
    int cocok = 0;
    int lebih = 0;

    adrTopping C = P->firstTopping;
    while (C != nullptr) {
        int diminta = C->info.jumlah;
        int ada = hitungLapisan(S, C->info.namaTopping);
        if (tampil) {
            cout << "  " << C->info.namaTopping << ": diminta " << diminta
                 << ", dibuat " << ada
                 << (ada == diminta ? "  [OK]" : "  [BEDA]") << "\n";
        }
        totalDiminta += diminta;

        if (ada >= diminta) {
            cocok += diminta;
            lebih += (ada - diminta);
        } else {
            cocok += ada;
        }
        C = C->next;
    }

    for (int i = 0; i < Max_Menu; i++) {
        if (searchTopping(P, MENU_TOPPING[i]) == nullptr) {
            int ekstra = hitungLapisan(S, MENU_TOPPING[i]);
            if (ekstra > 0) {
                if (tampil) {
                    cout << "  " << MENU_TOPPING[i] << ": tidak diminta, dibuat "
                         << ekstra << "  [BEDA]\n";
                }
                lebih += ekstra;
            }
        }
    }
    if (tampil) {
        cout << "  Lapisan berlebih/salah: " << lebih << "\n";
    }

    if (!adaAdonan || !adaSaus) {
        return 0;
    }
    if (totalDiminta == 0) {
        if (ukuranStack(S) == 2) {
            return 100;
        } else {
            return 0;
        }
    }

    int poin = cocok - lebih;
    if (poin < 0) {
        poin = 0;
    }
    return (poin * 100) / totalDiminta;
}

// modeCek: 2 = cek lengkap (Easy), 1 = petunjuk saja (Medium), 0 = tanpa cek (Hard)
int sajikanPizza(adrPesanan &aktif, StackPizza &S, int modeCek) {
    if (isEmpty(S)) {
        cout << "Pizza belum dirakit.\n";
        return -1;
    }
    if (modeCek >= 1) {
        tampilTiket(aktif);
        tampilStack(S);
    }

    int skor = cekKecocokanPizza(aktif, S, modeCek == 2);
    if (modeCek == 2) {
        cout << "  Skor kecocokan: " << skor << "%\n\n";
        if (skor == 100) {
            cout << "Pizza SUDAH SESUAI pesanan.\n";
            cout << "Apakah Anda yakin ingin menyajikannya?\n";
        } else {
            cout << "PERINGATAN: pizza BELUM SESUAI pesanan.\n";
            cout << "Apakah Anda yakin menyajikan dengan skor " << skor << "%?\n";
        }
    } else if (modeCek == 1) {
        if (skor == 100) {
            cout << "\nPetunjuk: pizza terlihat sesuai pesanan.\n";
        } else {
            cout << "\nPetunjuk: ada lapisan yang belum sesuai pesanan.\n";
        }
        cout << "Apakah Anda yakin ingin menyajikan pizza ini?\n";
    } else {
        cout << "\nApakah Anda yakin ingin menyajikan pizza ini?\n";
    }
    cout << "1. Ya, sajikan  0. Tidak, kembali merakit\n";
    if (bacaAngka("Pilih: ", 0, 1) == 0) {
        cout << "Batal disajikan. Pizza masih bisa diperbaiki.\n";
        return -1;
    }

    int bintang = bintangPelanggan(skor);
    aktif->info.status = "selesai";
    cout << "\n- - - - - PENILAIAN - - - - -\n";
    cout << "Pesanan #" << aktif->info.idPesanan << " (" << aktif->info.namaPelanggan
         << ") " << aktif->info.status << " -> Skor: " << skor << "%\n";
    cout << "Kepuasan pelanggan: ";
    tampilBintang(bintang);
    cout << " " << reaksiPelanggan(bintang) << "\n";

    kosongkanStack(S);
    aktif = nullptr;
    return skor;
}
