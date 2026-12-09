//ini kode anggota 2
#include <stdio.h>
#include <string.h>
#include "restoran.h"

// Membaca status meja dari reservasi.txt saat program mulai
void bacaReservasi(struct Reservasi meja[], int jml) {
    FILE *f = fopen("reservasi.txt", "r");
    if (f != NULL) {
        int no, st;
        char org[30];
        // Baca format: nomor_meja status nama_tamu
        while (fscanf(f, "%d %d %s", &no, &st, org) == 3) {
            if (no >= 1 && no <= jml) {
                meja[no - 1].terisi = st;
                strcpy(meja[no - 1].nama, org);
            }
        }
        fclose(f);
    }
}

// Menyimpan status semua meja ke reservasi.txt
void simpanReservasi(struct Reservasi meja[], int jml) {
    FILE *f = fopen("reservasi.txt", "w");
    if (f != NULL) {
        for (int i = 0; i < jml; i++) {
            fprintf(f, "%d %d %s\n", meja[i].noMeja, meja[i].terisi, meja[i].nama);
        }
        fclose(f);
    }
}

// Memesan meja yang masih kosong
void pesanMeja(struct Reservasi meja[], int jml) {
    int no;
    printf("\n--- STATUS MEJA ---\n");
    for (int i = 0; i < jml; i++) {
        if (meja[i].terisi == 0) {
            printf("Meja %d : Kosong\n", meja[i].noMeja);
        } else {
            printf("Meja %d : Terisi (%s)\n", meja[i].noMeja, meja[i].nama);
        }
    }

    printf("Pilih nomor meja: ");
    scanf("%d", &no);

    // Cek nomor valid dan meja belum terisi
    if (no >= 1 && no <= jml && meja[no - 1].terisi == 0) {
        printf("Nama tamu (tanpa spasi): ");
        scanf("%s", meja[no - 1].nama);
        meja[no - 1].terisi = 1;    // Tandai meja jadi terisi
        simpanReservasi(meja, jml); // Simpan perubahan ke file
        printf("Meja %d berhasil dipesan!\n", no);
    } else {
        printf("Meja tidak tersedia atau nomor salah!\n");
    }
}

// Membatalkan pesanan meja agar kembali kosong
void batalMeja(struct Reservasi meja[], int jml) {
    int no;
    printf("Masukkan nomor meja yang dibatalkan: ");
    scanf("%d", &no);

    if (no >= 1 && no <= jml && meja[no - 1].terisi == 1) {
        meja[no - 1].terisi = 0;        // Ubah status jadi kosong lagi
        strcpy(meja[no - 1].nama, "-"); // Hapus nama tamu
        simpanReservasi(meja, jml);     // Simpan perubahan ke file
        printf("Reservasi meja %d dibatalkan!\n", no);
    } else {
        printf("Meja memang kosong atau nomor salah!\n");
    }
}