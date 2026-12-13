#include <stdio.h>
#include <string.h>
#include "toko.h"

/* Menghitung nominal diskon: berlaku jika total belanja lebih dari
 * MIN_BAYAR_DISKON, besarnya MAX_DISKON persen (nilai dari toko.h) */
static int hitungDiskon(int total) {
    if (total > MIN_BAYAR_DISKON) {
        return (int)((long long)total * MAX_DISKON / 100);
    }
    return 0;
}

/* Mengisi keranjang belanja; mengembalikan jumlah jenis barang di keranjang */
static int isiKeranjang(const struct Toko *t, struct Transaksi keranjang[], int *totalBelanja) {
    char kode[10];
    int banyak = 0;
    int i, k;
    int jumlah, sisa, harga;

    *totalBelanja = 0;

    do {
        bacaKode(kode);
        i = cariIndeks(t, kode);

        if (i == -1) {
            printf("Barang tidak ditemukan.\n");
            continue;
        }

        harga = t->barang[i].harga;

        /* Cari apakah barang sudah ada di keranjang */
        for (k = 0; k < banyak; k++) {
            if (strcmp(keranjang[k].kodeBarang, kode) == 0) {
                break;
            }
        }

        /* Stok tersedia = stok gudang dikurangi yang sudah di keranjang */
        sisa = t->barang[i].stok;
        if (k < banyak) {
            sisa -= keranjang[k].jumlah;
        }

        printf("%s | Harga %d | Stok tersedia %d\n", t->barang[i].nama, harga, sisa);
        jumlah = bacaAngka("Jumlah      : ", 1, MAX_STOK);

        if (jumlah > sisa) {
            printf("Stok tidak cukup. Barang tidak diproses.\n");
        } else if (*totalBelanja + jumlah * harga > MAX_UANG) {
            printf("Total belanja terlalu besar. Barang tidak diproses.\n");
        } else {
            /* Barang baru: buat entri baru di keranjang */
            if (k == banyak) {
                strcpy(keranjang[k].kodeBarang, kode);
                keranjang[k].jumlah = 0;
                keranjang[k].total = 0;
                banyak++;
            }
            keranjang[k].jumlah += jumlah;
            keranjang[k].total += jumlah * harga;
            *totalBelanja += jumlah * harga;
        }
    } while (bacaYaTidak("Tambah barang lagi? (y/n): "));

    return banyak;
}

/* Mencetak struk transaksi */
static void cetakStruk(const struct Toko *t, const struct Transaksi keranjang[],
                       int banyak, int total, int diskon, int bayar,
                       const char *tanggal, const char *kasir) {
    int k, i;

    printf("\n=================== TOKO SEJAHTERA ===================\n");
    printf("No. Transaksi : %d\n", keranjang[0].idTransaksi);
    printf("Tanggal       : %s\n", tanggal);
    printf("Kasir         : %s\n", kasir);
    printf("------------------------------------------------------\n");
    printf("%-30s %6s %14s\n", "Barang", "Jumlah", "Subtotal");

    for (k = 0; k < banyak; k++) {
        i = cariIndeks(t, keranjang[k].kodeBarang);
        printf("%-30.30s %6d %14d\n",
               t->barang[i].nama, keranjang[k].jumlah, keranjang[k].total);
    }

    printf("------------------------------------------------------\n");
    printf("%-37s %14d\n", "TOTAL", total);
    printf("%-37s %14d\n", "Diskon", diskon);
    printf("%-37s %14d\n", "Total akhir", total - diskon);
    printf("%-37s %14d\n", "Uang bayar", bayar);
    printf("%-37s %14d\n", "Kembalian", bayar - (total - diskon));
    printf("======================================================\n");
}

/* Proses satu transaksi penjualan dari awal sampai struk tercetak */
void transaksiPenjualan(struct Toko *t, const char *kasir) {
    struct Transaksi keranjang[MAX_BARANG];     /* belanjaan transaksi ini saja */
    FILE *fRiwayat, *fTanggal;
    char tanggal[40];
    int banyak, total, diskon, totalAkhir, persen, bayar, id;
    int i, k, h;
    int tgl, bln, thn, hari, senin;

    if (t->jumlahBarang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    /* 1. Tanggal -> hari (1-7) dan tanggal Senin minggu itu */
    printf("\nTanggal transaksi\n");
    bacaTanggal(&tgl, &bln, &thn);
    hari = hariKe(nomorHari(tgl, bln, thn));
    senin = awalMinggu(nomorHari(tgl, bln, thn));
    sprintf(tanggal, "%s, %02d-%02d-%d", namaHari(hari), tgl, bln, thn);
    printf("%s\n", tanggal);

    /* 2. Isi keranjang */
    tampilBarang(t, 0, t->jumlahBarang);
    banyak = isiKeranjang(t, keranjang, &total);
    if (banyak == 0) {
        printf("Tidak ada barang yang dibeli.\n");
        return;
    }

    /* 3. Hitung diskon (batas dan persen dari toko.h), lalu pembayaran */
    diskon = hitungDiskon(total);
    totalAkhir = total - diskon;
    persen = (diskon > 0) ? MAX_DISKON : 0;     /* persen yang dicatat ke riwayat */

    printf("\nTotal belanja: %d\n", total);
    if (diskon > 0) {
        printf("Diskon %d%% diterapkan: -%d\n", MAX_DISKON, diskon);
        printf("Total belanja setelah diskon: %d\n", totalAkhir);
    }

    /* Ketik 0 untuk batal */
    do {
        bayar = bacaAngka("Uang bayar (0 = batal): ", 0, MAX_UANG);

        if (bayar == 0 && totalAkhir > 0) {
            printf("Transaksi dibatalkan.\n");
            return;
        }
        if (bayar < totalAkhir) {
            printf("Uang kurang %d.\n", totalAkhir - bayar);
        }
    } while (bayar < totalAkhir);

    /* 4. Buka file lebih dulu. Jika gagal, batal sebelum stok diubah. */
    id = idBerikutnya();
    fRiwayat = fopen(FILE_RIWAYAT, "a");
    fTanggal = fopen(FILE_TANGGAL, "a");
    if (fRiwayat == NULL || fTanggal == NULL) {
        if (fRiwayat != NULL) {
            fclose(fRiwayat);
        }
        if (fTanggal != NULL) {
            fclose(fTanggal);
        }
        printf("File riwayat tidak bisa dibuka. Transaksi dibatalkan.\n");
        return;
    }

    /* 5. Transaksi di minggu yang lebih baru: matriks dimulai dari nol */
    if (t->mingguAktif == 0 || senin > t->mingguAktif) {
        for (i = 0; i < MAX_BARANG; i++) {
            for (h = 0; h < JUMLAH_HARI; h++) {
                t->penjualan[i][h] = 0;
            }
        }
        t->mingguAktif = senin;
        printf("Minggu baru dimulai, matriks penjualan dikosongkan.\n");
    }

    /* 6. Kurangi stok, isi matriks, catat riwayat */
    for (k = 0; k < banyak; k++) {
        keranjang[k].idTransaksi = id;
        keranjang[k].hari = hari;
        keranjang[k].diskon = persen;

        i = cariIndeks(t, keranjang[k].kodeBarang);
        t->barang[i].stok -= keranjang[k].jumlah;

        /* Hanya jika masih minggu yang dicatat */
        if (senin == t->mingguAktif) {
            t->penjualan[i][hari - 1] += keranjang[k].jumlah;
        }

        fprintf(fRiwayat, "%d;%s;%d;%d;%d;%d\n", id, keranjang[k].kodeBarang,
                keranjang[k].jumlah, keranjang[k].total, hari, keranjang[k].diskon);
    }
    fprintf(fTanggal, "%d;%d;%d;%d\n", id, tgl, bln, thn);

    fclose(fRiwayat);
    fclose(fTanggal);

    /* 7. Cetak struk dan simpan data */
    cetakStruk(t, keranjang, banyak, total, diskon, bayar, tanggal, kasir);
    simpanData(t);                              /* langsung simpan agar data selalu cocok */
}