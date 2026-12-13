//Modul A -(sampe) - manajemen barang
#include <stdio.h>
#include <string.h>
#include "toko.h"

//Modul A - (sampe) - Mencari posisi barang berdasarkan kode barang
int cariIndeks(const struct Toko *t, const char *kode)
{
    int i;

    for (i = 0; i < t->jumlahBarang; i++)
        if (strcmp(t->barang[i].kode, kode) == 0)
            return i;
    return -1;
}
//Modul A - (sampe) -  Menampilkan data barang dalam bentuk tabel
void tampilBarang(const struct Toko *t, int dari, int sampai)
{
    int i;

    if (t->jumlahBarang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }
    printf("\n%-10s %-39s %10s %7s\n", "Kode", "Nama", "Harga", "Stok");
    printf("---------------------------------------------------------------------\n");
    for (i = dari; i < sampai; i++)
        printf("%-10s %-39s %10d %7d\n", t->barang[i].kode, t->barang[i].nama,
               t->barang[i].harga, t->barang[i].stok);
}

