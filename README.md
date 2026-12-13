# Papa's Pizzeria: Customer Order & Pizza Building

Simulasi berbasis console (C++) yang mereplikasi mekanik **Customer Order & Pizza Building** dari game *Papa's Pizzeria*. Pemain berperan sebagai koki yang melayani antrean pelanggan, mengelola pesanan, merakit pizza lapisan demi lapisan, lalu menyajikannya untuk dinilai.

Proyek ini dibuat untuk **Tugas Besar Struktur Data, Semester Ganjil 2026/2027**.

## Deskripsi Proyek

Setiap pelanggan datang dengan pesanan berisi satu atau beberapa jenis topping. Pesanan masuk ke antrean, diproses satu per satu, dan pizza dirakit dari Adonan, Saus, lalu topping. Saat disajikan, pizza dinilai berdasarkan kecocokannya dengan pesanan, dan pelanggan memberi bintang. Skor rata-rata seluruh pelanggan menentukan menang atau kalahnya sesi.

## Fitur

- **Tiga mode kesulitan** (Easy, Medium, Hard) dengan parameter berbeda.
- **Pembangkitan pesanan acak** (nama pelanggan, jenis topping, dan jumlah porsi) memakai pengacak buatan sendiri berbasis Linear Congruential Generator, tanpa `rand()`.
- **Antrean pelanggan**: panggil pelanggan baru, lihat antrean, dan cari pesanan berdasarkan ID.
- **Kelola topping**: tambah atau hapus topping pada pesanan yang masih menunggu.
- **Proses pesanan** (dequeue) dan **perakitan pizza** (push lapisan), dengan **undo lapisan** (pop) yang jatahnya dibatasi per mode.
- **Pemeriksaan kecocokan pizza** dengan tingkat bantuan berbeda per mode.
- **Penilaian pelanggan** berupa skor, bintang, dan reaksi, serta rata-rata bintang di akhir sesi.
- **Riwayat sesi**: tampilkan semua riwayat, cari berdasarkan nama koki, dan hapus berdasarkan nomor sesi.

## Mode Kesulitan

| Parameter | Easy | Medium | Hard |
|---|:-:|:-:|:-:|
| Antrean awal | 2 | 3 | 5 |
| Total pelanggan | 3 | 5 | 8 |
| Jenis topping per pesanan | 1 | 1-2 | 2-4 |
| Porsi maksimal per topping | 1 | 2 | 3 |
| Jatah undo per pesanan | Tak terbatas | 3 | 1 |
| Skor lulus (rata-rata) | 50% | 70% | 90% |
| Pemeriksaan pizza | Rincian + skor | Petunjuk umum | Tidak ada |

## Aturan Penilaian

**Skor kecocokan** = (porsi sesuai - porsi berlebih/tidak diminta) / total porsi diminta x 100%

| Skor | Bintang |
|:-:|:-:|
| 100% | 5 |
| 80-99% | 4 |
| 60-79% | 3 |
| 30-59% | 2 |
| < 30% | 1 |

Sesi dinyatakan **MENANG** jika seluruh pelanggan terlayani dan rata-rata skor mencapai skor lulus mode. Jika tidak, **KALAH**. Sesi yang dihentikan sebelum selesai berstatus **BELUM SELESAI**.

## Struktur Data

| Struktur Data | Tipe pada Program | Kegunaan |
|---|---|---|
| Queue (linked list) | `QueuePesanan` | Antrean pelanggan, pencarian, dan pemrosesan pesanan |
| Multi Linked List | `elmPesanan` dan `elmTopping` | Daftar topping pada setiap pesanan |
| Stack | `StackPizza` | Lapisan pizza, push, dan undo (pop) |
| Single Linked List | `ListRiwayat` | Riwayat sesi: tampil, cari, dan hapus |
| Array statis | `DAFTAR_LEVEL`, `MENU_TOPPING`, `NAMA_PELANGGAN` | Konfigurasi mode, menu topping, dan daftar nama |

## Struktur Berkas

| Berkas | Isi |
|---|---|
| `head.h` | Konstanta, tipe bentukan, ADT, dan prototype |
| `pizza.cpp` | Implementasi seluruh struktur data dan subprogram |
| `main.cpp` | Program utama (alur sesi dan menu) |

## Cara Menjalankan

**Prasyarat:** compiler C++ (misalnya GCC/g++ atau Code::Blocks).

**Dengan terminal:**

```bash
g++ main.cpp pizza.cpp -o pizza
./pizza          # Linux/macOS
pizza.exe        # Windows
```

**Dengan Code::Blocks:** buka berkas `tubes-std-kelompok-8.cbp`, lalu pilih *Build and Run*.

## Cara Bermain

1. Masukkan nama koki dan pilih mode (1-3).
2. Gunakan menu berikut:

| Menu | Fungsi |
|:-:|---|
| 1 | Panggil pelanggan (enqueue) |
| 2 | Lihat antrean |
| 3 | Cari pesanan |
| 4 | Kelola topping (hanya pesanan yang masih menunggu) |
| 5 | Proses pesanan (dequeue) |
| 6 | Tambah lapisan pizza (push) |
| 7 | Undo lapisan (pop) |
| 8 | Lihat tiket dan pizza |
| 9 | Sajikan dan cek kecocokan |
| 0 | Keluar sesi |

3. Ulangi sampai seluruh pelanggan dilayani, lalu lihat hasil dan riwayat sesi.

## Anggota Kelompok 8

| Nama | NIM |
|---|---|
| Dhiyaa Lathifah Mahmudah | 103052500064 |
| Sabina Aprilia Ichsani Putri | 103052500053 |
| Fatin Nayhan | 103052500103 |