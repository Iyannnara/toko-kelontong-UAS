//Modul B (Farez)
#ifndef TOKO_H
#define TOKO_H
#include <stdio.h>

//Modul B (Farez)
#define MAX_HARGA 1000000000
#define TAHUN_MIN 1900
#define TAHUN_MAX 2100

//Modul B (Farez)
#define FILE_RIWAYAT "riwayat_transaksi.txt"
#define FILE_TANGGAL "tanggal_transaksi.txt"

//Login (Diah)
#define MAX_KASIR      20                        
#define PANJANG_AKUN   20                       
#define MIN_PASSWORD   4   
//File
#define FILE_OWNER     "akun_owner.txt"          
#define FILE_KASIR     "akun_kasir.txt"  

//Modul B (Farez)
struct Transaksi {
  int idTransaksi;
  char kodeBarang[10];
  int jumlah;
  int total;
  int hari;
};

//Modul B, deklarasi tipe data transaksiPenjualan (Farez) 
void transaksiPenjualan(struct Toko *t, const char *kasir);

//Hasil login (diah)
#define LOGIN_KELUAR   0                         //pilihan keluar
#define PERAN_OWNER    1                         //login sebagai owner
#define PERAN_KASIR    2                         //login sebagai kasir
#define LOGIN_GAGAL    3                         //login gagal
//Struct Akun: username dan password
struct Akun {
    char username[PANJANG_AKUN];
    char password[PANJANG_AKUN];
};
