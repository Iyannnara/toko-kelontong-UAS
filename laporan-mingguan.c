#include <stdio.h>
#include <string.h>
#include "toko.h"

int totalPenjualanBarang(int matriks[][JUMLAH_HARI], int indeks) {
    int total = 0;
    int hari;

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        total += matriks[indeks][hari];
    }

    return total;
}

int totalPenjualanHari(int matriks[][JUMLAH_HARI], int jumlahBarang, int hari) {
    int total = 0;
    int i;

    for (i = 0; i < jumlahBarang; i++) {
        total += matriks[i][hari];
    }

    return total;
}

void hitungPenjualan(struct Toko *t, int senin, int matriks[][JUMLAH_HARI], double pendapatan[]) {
    FILE *fRiwayat, *fTanggal;
    struct Transaksi tr;
    int idT = 0, nomorT = 0, adaT;
    int i, hari;

    for (i = 0; i < t->jumlahBarang; i++) {
        for (hari = 0; hari < JUMLAH_HARI; hari++) {
            matriks[i][hari] = 0;
        }
    }

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        pendapatan[hari] = 0;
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
        while (adaT && idT < tr.idTransaksi) {
            adaT = bacaTanggalTransaksi(fTanggal, &idT, &nomorT);
        }
        if (!adaT) {
            break;
        }

        if (idT == tr.idTransaksi && nomorT >= senin && nomorT <= senin + 6) {
            hari = nomorT - senin;
            i = cariIndeks(t, tr.kodeBarang);
            if (i != -1) {
                matriks[i][hari] += tr.jumlah;
            }
            pendapatan[hari] += (double)tr.total * (100 - tr.diskon) / 100.0;
        }
    }

    fclose(fRiwayat);
    fclose(fTanggal);
}

void tampilkanPeriode(FILE *file, int senin) {
    int d1, m1, y1, d2, m2, y2;

    tanggalDariNomor(senin, &d1, &m1, &y1);
    tanggalDariNomor(senin + 6, &d2, &m2, &y2);

    fprintf(file, "\n=============== LAPORAN MINGGUAN ===============\n");
    fprintf(file, "Periode: Senin %02d-%02d-%d s/d Minggu %02d-%02d-%d\n",
            d1, m1, y1, d2, m2, y2);
}

void tampilkanMatriksPenjualan(struct Toko *t, FILE *file, int senin, int matriks[][JUMLAH_HARI]) {
    int i, hari;
    int d, m, y;
    int totalSemua = 0;
    char tanggal[10];

    fprintf(file, "\n========== MATRIKS PENJUALAN ==========\n");

    fprintf(file, "%-10s %-18s", "Kode", "Nama");

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        fprintf(file, "%8.3s", namaHari(hari + 1));
    }

    fprintf(file, "%10s\n", "Total");
    fprintf(file, "%-29s", "");

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        tanggalDariNomor(senin + hari, &d, &m, &y);
        sprintf(tanggal, "%02d/%02d", d, m);
        fprintf(file, "%8s", tanggal);
    }

    fprintf(file, "\n");

    for (i = 0; i < t->jumlahBarang; i++) {
        fprintf(file, "%-10s %-18.18s",
                t->barang[i].kode,
                t->barang[i].nama);

        for (hari = 0; hari < JUMLAH_HARI; hari++) {
            fprintf(file, "%8d", matriks[i][hari]);
        }

        fprintf(file, "%10d\n", totalPenjualanBarang(matriks, i));
    }

    fprintf(file, "---------------------------------------------------------------------------------------------\n");
    fprintf(file, "%-29s", "Total per hari");

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        fprintf(file, "%8d", totalPenjualanHari(matriks, t->jumlahBarang, hari));
        totalSemua += totalPenjualanHari(matriks, t->jumlahBarang, hari);
    }

    fprintf(file, "%10d\n", totalSemua);
}

void tampilkanPendapatan(FILE *file, int senin, const double pendapatan[]) {
    double seminggu = 0;
    int hari;
    int d, m, y;

    fprintf(file, "\n====== PENDAPATAN HARIAN (SETELAH DISKON) ======\n");

    for (hari = 0; hari < JUMLAH_HARI; hari++) {
        tanggalDariNomor(senin + hari, &d, &m, &y);
        fprintf(file, "%-7s %02d-%02d-%d : Rp%.0f\n", namaHari(hari + 1), d, m, y, pendapatan[hari]);
        seminggu += pendapatan[hari];
    }

    fprintf(file, "---------------------------------------\n");
    fprintf(file, "TOTAL MINGGUAN: Rp%.0f\n", seminggu);
}

void tampilkanBarangTerlaris(struct Toko *t, FILE *file, int matriks[][JUMLAH_HARI]) {
    int i;
    int indeksTerlaris = -1;
    int jumlahTerbanyak = 0;
    int total;

    fprintf(file, "\n========== BARANG PALING LARIS ==========\n");

    for (i = 0; i < t->jumlahBarang; i++) {
        total = totalPenjualanBarang(matriks, i);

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

void tampilkanPeringatanStok(struct Toko *t, FILE *file) {
    int i;
    int ditemukan = 0;

    fprintf(file, "\n========== PERINGATAN STOK ==========\n");

    for (i = 0; i < t->jumlahBarang; i++) {
        if (t->barang[i].stok < BATAS_STOK) {
            fprintf(file, "PERINGATAN: %s (Kode: %s), stok tersisa %d\n",
                    t->barang[i].nama,
                    t->barang[i].kode,
                    t->barang[i].stok);

            ditemukan = 1;
        }
    }

    if (!ditemukan) {
        fprintf(file, "Tidak ada barang dengan stok di bawah %d.\n", BATAS_STOK);
    }
}

void buatLaporanMingguan(struct Toko *t, FILE *file, int senin, int matriks[][JUMLAH_HARI], double pendapatan[]) {
    tampilkanPeriode(file, senin);
    tampilkanMatriksPenjualan(t, file, senin, matriks);
    tampilkanPendapatan(file, senin, pendapatan);
    tampilkanBarangTerlaris(t, file, matriks);
    tampilkanPeringatanStok(t, file);
}

int pilihMinggu(void) {
    int tgl, bln, thn;

    printf("\nMasukkan tanggal mana pun di minggu yang ingin dilaporkan\n");
    bacaTanggal(&tgl, &bln, &thn);

    return awalMinggu(nomorHari(tgl, bln, thn));
}

void menuLaporanMingguan(struct Toko *t) {
    int matriks[MAX_BARANG][JUMLAH_HARI];
    double pendapatan[JUMLAH_HARI];
    int pilihan;
    int senin;
    FILE *file;

    do {
        printf("\n====================================\n");
        printf("         LAPORAN MINGGUAN\n");
        printf("====================================\n");
        printf("1. Tampilkan laporan\n");
        printf("2. Ekspor laporan ke file\n");
        printf("0. Kembali\n");
        printf("====================================\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 2);

        switch (pilihan) {
            case 1:
                senin = pilihMinggu();
                hitungPenjualan(t, senin, matriks, pendapatan);
                buatLaporanMingguan(t, stdout, senin, matriks, pendapatan);
                break;

            case 2:
                senin = pilihMinggu();
                hitungPenjualan(t, senin, matriks, pendapatan);
                file = fopen(FILE_LAPORAN, "w");

                if (file == NULL) {
                    printf("Gagal membuat file laporan!\n");
                } else {
                    buatLaporanMingguan(t, file, senin, matriks, pendapatan);
                    fclose(file);

                    printf("Laporan berhasil disimpan ke %s\n", FILE_LAPORAN);
                }
                break;

            case 0:
                printf("Kembali ke menu utama.\n");
                break;
        }

    } while (pilihan != 0);
}
