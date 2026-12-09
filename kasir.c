//ini kode anggota 3

#include <stdio.h>
#include <string.h>
#include "restoran.h"

// Membaca riwayat transaksi dari transaksi.txt dan menjumlahkan total pendapatan lama
void bacaTransaksi(struct Transaksi trx[], int *jmlTrx, int *totalPendapatan) {
    FILE *f = fopen("transaksi.txt", "r"); // Buka file mode baca ("r")
    *jmlTrx = 0;
    *totalPendapatan = 0;

    if (f != NULL) {
        // Baca format: namaMenu qty totalBayar
        while (fscanf(f, "%s %d %d", trx[*jmlTrx].namaMenu, &trx[*jmlTrx].qty, &trx[*jmlTrx].totalBayar) == 3) {
            *totalPendapatan += trx[*jmlTrx].totalBayar; // Tambahkan ke total pendapatan lewat pointer
            (*jmlTrx)++;
        }
        fclose(f);
    }
}

// Menyimpan seluruh riwayat transaksi ke transaksi.txt agar permanen
void simpanTransaksi(struct Transaksi trx[], int jmlTrx) {
    FILE *f = fopen("transaksi.txt", "w"); // Buka file mode tulis ("w")
    if (f != NULL) {
        for (int i = 0; i < jmlTrx; i++) {
            fprintf(f, "%s %d %d\n", trx[i].namaMenu, trx[i].qty, trx[i].totalBayar);
        }
        fclose(f);
    }
}

// Proses pembayaran pesanan, hitung pajak 10%, kembalian, lalu simpan transaksi
void bayarPesanan(struct Menu menu[], int jml, struct Transaksi trx[], int *jmlTrx, int *totalPendapatan) {
    int pilih, qty, total, pajak, akhir, uang;

    if (jml == 0) {
        printf("Menu masih kosong, tambah menu dulu!\n");
        return;
    }

    lihatMenu(menu, jml);
    printf("Pilih nomor menu : ");
    scanf("%d", &pilih);
    printf("Jumlah porsi     : ");
    scanf("%d", &qty);

    if (pilih >= 1 && pilih <= jml && qty > 0) {
        total = menu[pilih - 1].harga * qty; // Hitung subtotal
        pajak = total * 10 / 100;            // Hitung pajak 10%
        akhir = total + pajak;               // Total akhir

        printf("Subtotal         : Rp%d\n", total);
        printf("Pajak 10%%        : Rp%d\n", pajak);
        printf("Total Bayar      : Rp%d\n", akhir);

        printf("Uang bayar       : Rp");
        scanf("%d", &uang);

        if (uang >= akhir) {
            printf("Kembalian        : Rp%d\n", uang - akhir);

            // Catat ke array transaksi jika kapasitas masih cukup (maks 100)
            if (*jmlTrx < 100) {
                strcpy(trx[*jmlTrx].namaMenu, menu[pilih - 1].nama);
                trx[*jmlTrx].qty = qty;
                trx[*jmlTrx].totalBayar = akhir;
                (*jmlTrx)++;
                simpanTransaksi(trx, *jmlTrx); // Simpan ke transaksi.txt
            }

            *totalPendapatan += akhir; // Update total pendapatan lewat pointer
        } else {
            printf("Uang kurang!\n");
        }
    } else {
        printf("Input salah!\n");
    }
}