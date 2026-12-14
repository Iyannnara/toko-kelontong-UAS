#include <stdio.h>
#include <string.h>
#include "toko.h"

/* Menghitung total barang terjual selama 7 hari */
int totalPenjualanBarang(struct Toko *t, int indeks) {
    int total = 0;
    int hari;

    for (hari = 0; hari < 7; hari++) {
        total += t->penjualan[indeks][hari];
    }

    return total;
}

/* Menghitung total seluruh barang terjual pada satu hari */
int totalPenjualanHari(struct Toko *t, int hari) {
    int total = 0;
    int i;

    for (i = 0; i < t->jumlahBarang; i++) {
        total += t->penjualan[i][hari];
    }

    return total;
}

/* Menghitung pendapatan tiap hari SETELAH diskon, untuk minggu yang dicatat matriks.
 * Sumbernya riwayat_transaksi.txt (total dan persen diskon) dan tanggal_transaksi.txt
 * (tanggal). Keduanya urut nomor transaksi, jadi dibaca bersamaan.
 * Hasil: pendapatan[0] = Senin ... pendapatan[6] = Minggu */
void hitungPendapatan(struct Toko *t, double pendapatan[]) {
    FILE *fRiwayat, *fTanggal;
    struct Transaksi tr;
    int idT = 0, nomorT = 0, adaT;
    int hari;

    for (hari = 0; hari < 7; hari++) {
        pendapatan[hari] = 0;
    }

    if (t->mingguAktif == 0) {
        return;
    }

    fRiwayat = fopen(FILE_RIWAYAT, "r");
    fTanggal = fopen(FILE_TANGGAL, "r");
    if (fRiwayat == NULL || fTanggal == NULL) {
        if (fRiwayat != NULL) {
            fclose(fRiwayat);
        }
        if (fTanggal != NULL) {
            fclose(fTanggal);
        }
        return;
    }

    adaT = bacaTanggalTransaksi(fTanggal, &idT, &nomorT);
    while (bacaRiwayat(fRiwayat, &tr)) {
        /* Susul nomor transaksi di file tanggal */
        while (adaT && idT < tr.idTransaksi) {
            adaT = bacaTanggalTransaksi(fTanggal, &idT, &nomorT);
        }
        if (!adaT) {
            break;
        }

        /* Hanya transaksi di minggu yang dicatat matriks */
        if (idT == tr.idTransaksi &&
            nomorT >= t->mingguAktif && nomorT <= t->mingguAktif + 6) {
            pendapatan[nomorT - t->mingguAktif] +=
                (double)tr.total * (100 - tr.diskon) / 100.0;
        }
    }

    fclose(fRiwayat);
    fclose(fTanggal);
}

/* Menampilkan matriks penjualan mingguan */
void tampilkanMatriksPenjualan(struct Toko *t, FILE *file) {
    int i, hari;
    int totalBarang;

    fprintf(file, "\n========== MATRIKS PENJUALAN ==========\n");

    fprintf(file, "%-10s %-18s", "Kode", "Nama");

    for (hari = 0; hari < 7; hari++) {
        fprintf(file, "%8d", hari + 1);
    }

    fprintf(file, "%10s\n", "Total");

    for (i = 0; i < t->jumlahBarang; i++) {
        totalBarang = totalPenjualanBarang(t, i);

        fprintf(file, "%-10s %-18s",
                t->barang[i].kode,
                t->barang[i].nama);

        for (hari = 0; hari < 7; hari++) {
            fprintf(file, "%8d", t->penjualan[i][hari]);
        }

        fprintf(file, "%10d\n", totalBarang);
    }

    fprintf(file, "-----------------------------------------------\n");
    fprintf(file, "%-29s", "Total per hari");

    for (hari = 0; hari < 7; hari++) {
        fprintf(file, "%8d", totalPenjualanHari(t, hari));
    }

    fprintf(file, "\n");
}

/* Menampilkan pendapatan harian dan mingguan (sudah dipotong diskon) */
void tampilkanPendapatan(FILE *file, const double pendapatan[]) {
    double seminggu = 0;
    int hari;

    fprintf(file, "\n====== PENDAPATAN HARIAN (SETELAH DISKON) ======\n");

    for (hari = 0; hari < 7; hari++) {
        fprintf(file, "Hari %d: Rp%.0f\n", hari + 1, pendapatan[hari]);
        seminggu += pendapatan[hari];
    }

    fprintf(file, "---------------------------------------\n");
    fprintf(file, "TOTAL MINGGUAN: Rp%.0f\n", seminggu);
}

/* Menentukan barang paling laris */
void tampilkanBarangTerlaris(struct Toko *t, FILE *file) {
    int i;
    int indeksTerlaris = -1;
    int jumlahTerbanyak = 0;
    int total;

    fprintf(file, "\n========== BARANG PALING LARIS ==========\n");

    for (i = 0; i < t->jumlahBarang; i++) {
        total = totalPenjualanBarang(t, i);

        if (total > jumlahTerbanyak) {
            jumlahTerbanyak = total;
            indeksTerlaris = i;
        }
    }

    if (indeksTerlaris == -1) {
        fprintf(file, "Belum ada transaksi penjualan.\n");
    } else {
        fprintf(file, "Nama barang : %s\n",
                t->barang[indeksTerlaris].nama);
        fprintf(file, "Kode barang : %s\n",
                t->barang[indeksTerlaris].kode);
        fprintf(file, "Jumlah terjual: %d\n",
                jumlahTerbanyak);
    }
}

/* Menampilkan peringatan stok menipis */
void tampilkanPeringatanStok(struct Toko *t, FILE *file) {
    int i;
    int ditemukan = 0;

    fprintf(file, "\n========== PERINGATAN STOK ==========\n");

    for (i = 0; i < t->jumlahBarang; i++) {
        if (t->barang[i].stok < 5) {
            fprintf(file, "PERINGATAN: %s (Kode: %s), stok tersisa %d\n",
                    t->barang[i].nama,
                    t->barang[i].kode,
                    t->barang[i].stok);

            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        fprintf(file, "Tidak ada barang dengan stok di bawah 5.\n");
    }
}

/* Membuat laporan mingguan */
void buatLaporanMingguan(struct Toko *t, FILE *file) {
    double pendapatan[7];

    hitungPendapatan(t, pendapatan);

    tampilkanMatriksPenjualan(t, file);
    tampilkanPendapatan(file, pendapatan);
    tampilkanBarangTerlaris(t, file);
    tampilkanPeringatanStok(t, file);
}

/* Menu laporan mingguan */
void menuLaporanMingguan(struct Toko *t) {
    int pilihan;
    FILE *file;

    do {
        printf("\n====================================\n");
        printf("         LAPORAN MINGGUAN\n");
        printf("====================================\n");
        printf("1. Tampilkan laporan\n");
        printf("2. Ekspor laporan ke file\n");
        printf("0. Kembali\n");
        printf("====================================\n");
        printf("Pilih menu: ");

        if (scanf("%d", &pilihan) != 1) {
            printf("Input harus berupa angka!\n");

            int c;
            while ((c = getchar()) != '\n' && c != EOF) {
            }

            continue;
        }

        while (getchar() != '\n') {
        }

        switch (pilihan) {
            case 1:
                buatLaporanMingguan(t, stdout);
                break;

            case 2:
                file = fopen("laporan_mingguan.txt", "w");

                if (file == NULL) {
                    printf("Gagal membuat file laporan!\n");
                } else {
                    buatLaporanMingguan(t, file);
                    fclose(file);

                    printf("Laporan berhasil disimpan ke laporan_mingguan.txt\n");
                }
                break;

            case 0:
                printf("Kembali ke menu utama.\n");
                break;

            default:
                printf("Pilihan tidak tersedia!\n");
        }

    } while (pilihan != 0);
}
