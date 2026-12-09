//ini kode anggota 4

#include <stdio.h>
#include "restoran.h"

// Menampilkan laporan meja, total pendapatan, riwayat transaksi, dan nested loop sederhana
void lihatLaporan(struct Reservasi meja[], int jmlMeja, struct Transaksi trx[], int jmlTrx, int totalPendapatan) {
    int terisi = 0;

    // Hitung jumlah meja yang sedang terisi
    for (int i = 0; i < jmlMeja; i++) {
        if (meja[i].terisi == 1) {
            terisi++;
        }
    }

    printf("\n--- LAPORAN RESTORAN ---\n");
    printf("Jumlah transaksi : %d\n", jmlTrx);
    printf("Total pendapatan : Rp%d\n", totalPendapatan);
    printf("Meja terisi      : %d dari %d meja\n", terisi, jmlMeja);

    // Tampilkan riwayat transaksi yang tersimpan di transaksi.txt
    printf("\n--- RIWAYAT TRANSAKSI ---\n");
    if (jmlTrx == 0) {
        printf("Belum ada transaksi.\n");
    } else {
        for (int i = 0; i < jmlTrx; i++) {
            printf("%d. %s (x%d) - Rp%d\n", i + 1, trx[i].namaMenu, trx[i].qty, trx[i].totalBayar);
        }
    }

    // Nested loop (perulangan bersarang): loop luar = meja, loop dalam = 3 slot waktu
    printf("\n--- REKAP SLOT MEJA (NESTED LOOP) ---\n");
    for (int i = 0; i < jmlMeja; i++) {
        printf("Meja %d: ", meja[i].noMeja);
        for (int s = 1; s <= 3; s++) {
            printf("[Slot %d] ", s);
        }
        printf("\n");
    }
}