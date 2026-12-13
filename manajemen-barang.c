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

//Modul A - (sampe) - menambahkan fitur pencarian barang
void cariBarang(const struct Toko *t)
{
    char kode[10];
    int i;

    bacaKode(kode);
    i = cariIndeks(t, kode);
    if (i == -1)
        printf("Barang tidak ditemukan.\n");
    else
        tampilBarang(t, i, i + 1);                
}

//Modul A - (sampe) - menambahkan fitur tambah barang
static void tambahBarang(struct Toko *t)
{
    struct Barang *b;

    if (t->jumlahBarang >= MAX_BARANG) {
        printf("Data barang sudah penuh (maksimal %d).\n", MAX_BARANG);
        return;
    }
    b = &t->barang[t->jumlahBarang];               
    bacaKode(b->kode);
    if (cariIndeks(t, b->kode) != -1) {
        printf("Kode %s sudah dipakai.\n", b->kode);
        return;
    }
    bacaTeks("Nama barang : ", b->nama, sizeof(b->nama));
    b->harga = bacaAngka("Harga       : ", 0, MAX_HARGA);
    b->stok = bacaAngka("Stok        : ", 0, MAX_STOK);
    t->jumlahBarang++;
    printf("Barang berhasil ditambahkan.\n");
}

