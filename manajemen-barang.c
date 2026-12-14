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

//Modul A - (sampe) - menambahkan fitur ubah harga dan stok
static void ubahBarang(struct Toko *t)
{
    char kode[10];
    int i, pilihan;

    bacaKode(kode);
    i = cariIndeks(t, kode);
    if (i == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    tampilBarang(t, i, i + 1);
    printf("\n1. Ubah harga\n2. Ubah stok\n0. Batal\n");
    pilihan = bacaAngka("Pilih: ", 0, 2);
    if (pilihan == 1)
        t->barang[i].harga = bacaAngka("Harga baru : ", 0, MAX_HARGA);
    else if (pilihan == 2)
        t->barang[i].stok = bacaAngka("Stok baru  : ", 0, MAX_STOK);
    if (pilihan != 0)
        printf("Data berhasil diubah.\n");
}

//Modul A - (Sampe) - Menghapus barang
static void hapusBarang(struct Toko *t)
{
    char kode[10];
    int i, j, konfirmasi;

    if (t->jumlahBarang == 0) {
        printf("Belum ada data barang.\n");
        return;
    }

    bacaKode(kode);
    i = cariIndeks(t, kode);
    if (i == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }

    tampilBarang(t, i, i + 1);
    printf("\nYakin ingin menghapus barang ini?\n1. Ya\n0. Batal\n");
    konfirmasi = bacaAngka("Pilih: ", 0, 1);

    if (konfirmasi == 1) {
        for (j = i; j < t->jumlahBarang - 1; j++) {
            t->barang[j] = t->barang[j + 1];
        }
        t->jumlahBarang--;
        printf("Barang berhasil dihapus.\n");
    } else {
        printf("Penghapusan dibatalkan.\n");
    }
}



//Modul A - (sampe) - menambahkan menu kelola barang
void menuBarang(struct Toko *t)
{
    int pilihan;

    do {
        printf("\n--- KELOLA BARANG ---\n");
        printf("1. Tambah barang\n2. Tampilkan semua barang\n");
        printf("3. Cari barang\n4. Ubah harga/stok\n 5. Hapus barang\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 5);
        switch (pilihan) {
        case 1: tambahBarang(t); break;
        case 2: tampilBarang(t, 0, t->jumlahBarang); break;
        case 3: cariBarang(t); break;
        case 4: ubahBarang(t); break;
        case 5: hapusBarang(t); break;
        }
    } while (pilihan != 0);
}
 
