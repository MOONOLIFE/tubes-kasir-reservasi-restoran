//ini kode PM

#include <stdio.h>
#include <string.h>
#include "restoran.h"

int main() {
    struct Menu menu[50];        // Maksimal 50 menu
    struct Reservasi meja[5];    // 5 meja restoran
    struct Transaksi trx[100];   // Maksimal 100 riwayat transaksi

    int jmlMenu = 0;
    int jmlTrx = 0;
    int totalPendapatan = 0;
    int pilih;

    // Siapkan 5 meja kosong di awal
    for (int i = 0; i < 5; i++) {
        meja[i].noMeja = i + 1;
        meja[i].terisi = 0;
        strcpy(meja[i].nama, "-");
    }

    // Muat data lama dari menu.txt, reservasi.txt, dan transaksi.txt
    bacaMenu(menu, &jmlMenu);
    bacaReservasi(meja, 5);
    bacaTransaksi(trx, &jmlTrx, &totalPendapatan);

    do {
        printf("\n=== KASIR & RESERVASI RESTORAN ===\n");
        printf("1. Lihat Menu\n");
        printf("2. Tambah Menu\n");
        printf("3. Pesan Meja\n");
        printf("4. Batal Meja\n");
        printf("5. Kasir / Bayar\n");
        printf("6. Laporan\n");
        printf("0. Keluar\n");
        printf("Pilih: ");
        scanf("%d", &pilih);

        if (pilih == 1) lihatMenu(menu, jmlMenu);
        else if (pilih == 2) tambahMenu(menu, &jmlMenu);
        else if (pilih == 3) pesanMeja(meja, 5);
        else if (pilih == 4) batalMeja(meja, 5);
        else if (pilih == 5) bayarPesanan(menu, jmlMenu, trx, &jmlTrx, &totalPendapatan);
        else if (pilih == 6) lihatLaporan(meja, 5, trx, jmlTrx, totalPendapatan);
        else if (pilih == 0) {
            simpanMenu(menu, jmlMenu);
            simpanReservasi(meja, 5);
            simpanTransaksi(trx, jmlTrx);
            printf("Semua data tersimpan. Sampai jumpa!\n");
        } else {
            printf("Pilihan tidak ada!\n");
        }
    } while (pilih != 0);

    return 0;
}