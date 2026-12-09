// main.cpp - Program utama Papa's Pizzeria
#include "head.h"

int main() {
    Pengacak R;
    ListRiwayat H;
    createPengacak(R);
    createListRiwayat(H);

    int sesiKe = 0;
    int mainLagi = 1;

    do {
        sesiKe++;
        QueuePesanan Q;
        StackPizza S;
        Level level;
        adrPesanan aktif = nullptr;
        int idTerakhir = 0;

        createQueue(Q);
        createStack(S);

        cout << "\n- - - - - SESI PERMAINAN #" << sesiKe << " - - - - -\n";
        string namaKoki;
        cout << "Nama koki: ";
        cin >> namaKoki;
        cout << "Selamat bekerja, Koki " << namaKoki << "!\n";

        cout << "Pilih mode: 1. Easy  2. Medium  3. Hard\n";
        level = DAFTAR_LEVEL[bacaAngka("Mode: ", 1, 3) - 1];

        acakUlang(R, namaKoki, sesiKe);

        int dilayani = 0, totalSkor = 0, totalBintang = 0, sisaUndo = 0;


        for (int i = 0; i < level.antreanAwal; i++) {
            generatePesanan(Q, idTerakhir, level, R);
        }

        int pilih;
        do {
            cout << "\n- - - - - PAPA'S PIZZERIA - - - - -\n";
            cout << level.nama << " | Dilayani " << dilayani << "/" << level.totalPelanggan << "\n";
            if (aktif != nullptr) {
                cout << "Dikerjakan: #" << aktif->info.idPesanan << " "
                     << aktif->info.namaPelanggan << " | top: " << peek(S) << "\n";
            }
            cout << " 1. Panggil pelanggan (enqueue)\n"
                    " 2. Lihat antrean\n"
                    " 3. Cari pesanan\n"
                    " 4. Kelola topping\n"
                    " 5. Proses pesanan (dequeue)\n"
                    " 6. Tambah lapisan (push)\n"
                    " 7. Undo lapisan (pop)\n"
                    " 8. Lihat tiket & pizza\n"
                    " 9. Sajikan & cek kecocokan\n"
                    " 0. Keluar sesi\n";
            pilih = bacaAngka("Pilih: ", 0, 9);

            if (pilih >= 6 && aktif == nullptr) {
                cout << "Belum ada pesanan yang dikerjakan (pilih menu 5).\n";
                continue;
            }
            switch (pilih) {
                case 1: generatePesanan(Q, idTerakhir, level, R); break;
                case 2: tampilAntrean(Q); break;
                case 3: {
                    adrPesanan P = pilihPesanan(Q, aktif);
                    if (P != nullptr) tampilTiket(P);
                    break;
                }
                case 4: menuTopping(Q, aktif); break;
                case 5: {
                    bool kosong = aktif == nullptr;
                    prosesPesanan(Q, aktif);
                    if (kosong && aktif != nullptr) sisaUndo = level.jatahUndo;
                    break;
                }
                case 6: tambahLapisanPizza(S); break;
                case 7:
                    if (sisaUndo == 0) {
                        cout << "Jatah undo habis.\n";
                    } else {
                        bool adaLapisan = !isEmpty(S);
                        undoLapisanPizza(S);
                        if (adaLapisan && sisaUndo > 0) {
                            sisaUndo--;
                            cout << "Sisa undo: " << sisaUndo << "\n";
                        }
                    }
                    break;
                case 8: tampilTiket(aktif); tampilStack(S); break;
                case 9: {
                    int skor = sajikanPizza(aktif, S, level.modeCek);
                    if (skor < 0) break;
                    totalSkor += skor;
                    totalBintang += bintangPelanggan(skor);
                    dilayani++;
                    if (dilayani == level.totalPelanggan) {
                        pilih = 0;
                    } else if (idTerakhir < level.totalPelanggan) {
                        generatePesanan(Q, idTerakhir, level, R);
                    }
                    break;
                }
            }
        } while (pilih != 0);

        int rata = 0;
        string statusAkhir = "BELUM SELESAI";
        if (dilayani > 0) {
            rata = totalSkor / dilayani;
            if (dilayani >= level.totalPelanggan) {
                if (rata >= level.skorLulus) {
                    statusAkhir = "MENANG";
                } else {
                    statusAkhir = "KALAH";
                }
            }
        }

        cout << "\n- - - - - HASIL " << level.nama << " - - - - -\n";
        cout << "  Pelanggan dilayani: " << dilayani << "/" << level.totalPelanggan << "\n";
        if (dilayani > 0) {
            cout << "  Rata-rata skor    : " << rata << "% (target " << level.skorLulus << "%)\n";
            cout << "  Kepuasan pelanggan: ";
            tampilRataBintang(totalBintang, dilayani);
            cout << "\n";
        }
        cout << "  Status            : " << statusAkhir << "\n";


        Riwayat dataSesi;
        dataSesi.sesiKe = sesiKe;
        dataSesi.namaKoki = namaKoki;
        dataSesi.namaLevel = level.nama;
        dataSesi.dilayani = dilayani;
        dataSesi.totalPelanggan = level.totalPelanggan;
        dataSesi.rataSkor = rata;
        dataSesi.totalBintang = totalBintang;
        dataSesi.status = statusAkhir;
        insertRiwayat(H, dataSesi);

        tampilRiwayat(H);

        mainLagi = menuAkhirSesi(H);
    } while (mainLagi == 1);

    cout << "Terima kasih!\n";
    return 0;
}
