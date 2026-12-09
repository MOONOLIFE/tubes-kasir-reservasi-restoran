//ini kode Angota 1
#include <stdio.h>
#include "restoran.h"

// Membaca data menu dari file menu.txt saat program baru dibuka
// Pointer int *jml dipakai agar perubahan jumlah menu langsung masuk ke main()
void bacaMenu(struct Menu menu[], int *jml) {
    FILE *f = fopen("menu.txt", "r"); // Buka file mode baca ("r")
    *jml = 0;                         // Mulai hitungan menu dari 0

    if (f != NULL) {
        // Baca baris demi baris format: nama harga
        while (fscanf(f, "%s %d", menu[*jml].nama, &menu[*jml].harga) == 2) {
            (*jml)++; // Tambah jumlah menu setiap 1 baris terbaca
        }
        fclose(f); // Tutup file setelah selesai
    }
}

// Menyimpan seluruh data menu ke menu.txt agar tidak hilang saat ditutup
void simpanMenu(struct Menu menu[], int jml) {
    FILE *f = fopen("menu.txt", "w"); // Buka file mode tulis ("w")
    if (f != NULL) {
        for (int i = 0; i < jml; i++) {
            fprintf(f, "%s %d\n", menu[i].nama, menu[i].harga);
        }
        fclose(f);
    }
}

// Menampilkan semua daftar menu ke layar
void lihatMenu(struct Menu menu[], int jml) {
    printf("\n--- DAFTAR MENU ---\n");
    if (jml == 0) {
        printf("Menu masih kosong.\n");
    } else {
        for (int i = 0; i < jml; i++) {
            printf("%d. %s - Rp%d\n", i + 1, menu[i].nama, menu[i].harga);
        }
    }
}

// Menambah 1 menu baru dan langsung menyimpannya ke menu.txt
void tambahMenu(struct Menu menu[], int *jml) {
    printf("Nama menu (tanpa spasi): ");
    scanf("%s", menu[*jml].nama);
    printf("Harga: ");
    scanf("%d", &menu[*jml].harga);

    (*jml)++;               // Naikkan jumlah menu lewat pointer
    simpanMenu(menu, *jml); // Simpan otomatis ke file
    printf("Menu berhasil ditambah!\n");
}