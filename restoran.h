// Header guard: mencegah file dibaca ganda saat compile
#ifndef RESTORAN_H
#define RESTORAN_H

// Struct untuk 1 data menu
struct Menu {
    char nama[30]; // Nama menu (tanpa spasi)
    int harga;     // Harga satuan
};

// Struct untuk 1 data meja
struct Reservasi {
    char nama[30]; // Nama tamu yang memesan
    int noMeja;    // Nomor meja (1 s.d. 5)
    int terisi;    // 0 = kosong, 1 = terisi
};

// Struct untuk 1 data transaksi yang tersimpan di transaksi.txt
struct Transaksi {
    char namaMenu[30]; // Nama menu yang dibeli
    int qty;           // Jumlah porsi
    int totalBayar;    // Total akhir termasuk pajak 10%
};

// Fungsi menu.c (Anggota 1)
void bacaMenu(struct Menu menu[], int *jml);
void simpanMenu(struct Menu menu[], int jml);
void lihatMenu(struct Menu menu[], int jml);
void tambahMenu(struct Menu menu[], int *jml);

// Fungsi reservasi.c (Anggota 2)
void bacaReservasi(struct Reservasi meja[], int jml);
void simpanReservasi(struct Reservasi meja[], int jml);
void pesanMeja(struct Reservasi meja[], int jml);
void batalMeja(struct Reservasi meja[], int jml);

// Fungsi kasir.c (Anggota 3)
void bacaTransaksi(struct Transaksi trx[], int *jmlTrx, int *totalPendapatan);
void simpanTransaksi(struct Transaksi trx[], int jmlTrx);
void bayarPesanan(struct Menu menu[], int jml, struct Transaksi trx[], int *jmlTrx, int *totalPendapatan);

// Fungsi laporan.c (Anggota 4)
void lihatLaporan(struct Reservasi meja[], int jmlMeja, struct Transaksi trx[], int jmlTrx, int totalPendapatan);

#endif