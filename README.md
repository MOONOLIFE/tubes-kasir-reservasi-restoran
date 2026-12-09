# Tubes-kasir-reservasi-restoran
# Sistem Kasir Restoran dan Reservasi Meja (CLI - Bahasa C)

## 1. Anggota Kelompok
* **Ketua (Arsitek Sistem & Integrasi):** [Nama Lengkap Ketua] - [NIM]
* **Anggota 1 (Modul Menu):** [Nama Lengkap Anggota 1] - [NIM]
* **Anggota 2 (Modul Reservasi Meja):** [Nama Lengkap Anggota 2] - [NIM]
* **Anggota 3 (Modul Kasir & Transaksi):** [Nama Lengkap Anggota 3] - [NIM]
* **Anggota 4 (Modul Laporan & Rekap):** [Nama Lengkap Anggota 4] - [NIM]
* **Anggota 5 (File Header, UI CLI & Dokumentasi):** [Nama Lengkap Anggota 5] - [NIM]

---

## 2. Deskripsi dan Skenario Program
Program ini adalah aplikasi kasir restoran dan manajemen reservasi meja berbasis terminal (CLI) menggunakan bahasa C. Program membantu operasional restoran dalam mencatat daftar menu, mengecek ketersediaan meja, melakukan pemesanan/pembatalan meja, menghitung pembayaran kasir beserta pajak restoran 10%, hingga menampilkan laporan pendapatan dan slot meja. Seluruh data disimpan secara permanen ke dalam file teks (`.txt`) agar tidak hilang saat program ditutup.

---

## 3. Alur Program
1. **Memuat Data Awal:** Program menyiapkan 5 data meja default lalu membaca data lama dari file `menu.txt`, `reservasi.txt`, dan `transaksi.txt`.
2. **Menampilkan Menu Utama:** Program menampilkan 7 pilihan menu (`1. Lihat Menu`, `2. Tambah Menu`, `3. Pesan Meja`, `4. Batal Meja`, `5. Kasir / Bayar`, `6. Laporan`, `0. Keluar`) dalam perulangan `do-while`.
3. **Menjalankan Fitur Pilihan:** Pengguna memilih fitur sesuai kebutuhan (kelola menu, reservasi meja, transaksi pembayaran, atau melihat laporan).
4. **Menyimpan Data & Keluar:** Setiap perubahan langsung disimpan ke file `.txt` dan diperbarui kembali saat pengguna memilih menu `0. Keluar`.

---

## 4. Struktur Data dan Variabel Utama
Program menggunakan 3 `struct` utama yang dideklarasikan di dalam `restoran.h`:
* **`struct Menu`**: Menyimpan `nama` (string nama makanan/minuman) dan `harga` (integer harga satuan).
* **`struct Reservasi`**: Menyimpan `nama` (nama pelanggan), `noMeja` (nomor meja 1–5), dan `terisi` (status `0` = kosong, `1` = terisi).
* **`struct Transaksi`**: Menyimpan `namaMenu` (item dibeli), `qty` (jumlah porsi), dan `totalBayar` (total akhir setelah pajak 10%).
* **Variabel Utama di `main()`**: `menu[50]`, `meja[5]`, `trx[100]`, `jmlMenu`, `jmlTrx`, dan `totalPendapatan`.

---

## 5. Daftar Fungsi dan Pembagian File
* **`restoran.h`**: Berisi deklarasi `struct Menu`, `struct Reservasi`, `struct Transaksi`, serta prototipe seluruh fungsi.
* **`main.c`**: Fungsi `main()` untuk inisialisasi data awal, perulangan menu utama, dan penghubung antar-modul.
* **`menu.c`**:
  * `bacaMenu(struct Menu menu[], int *jml)` — Membaca data menu dari `menu.txt`.
  * `simpanMenu(struct Menu menu[], int jml)` — Menyimpan data menu ke `menu.txt`.
  * `lihatMenu(struct Menu menu[], int jml)` — Menampilkan daftar menu ke layar.
  * `tambahMenu(struct Menu menu[], int *jml)` — Menambah menu baru ke array dan file.
* **`reservasi.c`**:
  * `bacaReservasi(struct Reservasi meja[], int jml)` — Membaca status meja dari `reservasi.txt`.
  * `simpanReservasi(struct Reservasi meja[], int jml)` — Menyimpan status meja ke `reservasi.txt`.
  * `pesanMeja(struct Reservasi meja[], int jml)` — Memesan meja yang kosong.
  * `batalMeja(struct Reservasi meja[], int jml)` — Membatalkan reservasi meja.
* **`kasir.c`**:
  * `bacaTransaksi(struct Transaksi trx[], int *jmlTrx, int *totalPendapatan)` — Memuat riwayat transaksi dan akumulasi pendapatan dari `transaksi.txt`.
  * `simpanTransaksi(struct Transaksi trx[], int jmlTrx)` — Menyimpan riwayat transaksi ke `transaksi.txt`.
  * `bayarPesanan(...)` — Menghitung subtotal, pajak 10%, total bayar, kembalian, dan menyimpan transaksi baru.
* **`laporan.c`**:
  * `lihatLaporan(...)` — Menampilkan total transaksi, total pendapatan, jumlah meja terisi/kosong, riwayat transaksi, dan rekap slot meja.

---

## 6. Implementasi Teknis Tambahan
* **File Handling (Wajib):** Diterapkan menggunakan `fopen()`, `fscanf()`, `fprintf()`, dan `fclose()` pada file `menu.txt`, `reservasi.txt`, dan `transaksi.txt`.
* **Pointer (+15%):** Diterapkan pada parameter fungsi seperti `int *jml`, `int *jmlTrx`, dan `int *totalPendapatan` agar perubahan nilai di dalam fungsi modul langsung memperbarui variabel di `main()`.
* **Nested Loop (Poin Plus):** Diterapkan pada fungsi `lihatLaporan()` di `laporan.c` (perulangan luar untuk iterasi daftar meja dan perulangan dalam untuk menampilkan 3 slot waktu per meja).

---

## 7. Cara Menjalankan Program
1. Pastikan seluruh file (`restoran.h`, `main.c`, `menu.c`, `reservasi.c`, `kasir.c`, `laporan.c`) berada dalam satu folder yang sama.
2. Buka terminal di folder tersebut, lalu lakukan kompilasi menggunakan GCC:
   ```bash
   gcc main.c menu.c reservasi.c kasir.c laporan.c -o restoran
