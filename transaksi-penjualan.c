#include <stdio.h>
#include <string.h>
#include "toko.h"

static int isiKeranjang(const struct Toko *t, struct Transaksi keranjang[], int *totalBelanja)
{
    char kode[10];
    int banyak = 0, i, k, jumlah, sisa, harga;

    *totalBelanja = 0;
    do {
        bacaKode(kode);
        i = cariIndeks(t, kode);

        if (i == -1) {
            printf("Barang tidak ditemukan.\n");
            continue;
        }

        harga = t->barang[i].harga;

        for (k = 0; k < banyak; k++) {
            if (strcmp(keranjang[k].kodeBarang, kode) == 0) {
                break;
            }
        }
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