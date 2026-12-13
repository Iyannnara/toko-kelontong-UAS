//Modul B (Farez)
#ifndef TOKO_H
#define TOKO_H
#include <stdio.h>

#define MAX_BARANG     20                        /* jumlah barang maksimal = baris matriks (dipakai juga B, C, D) */
#define MAX_KASIR      20                        /* jumlah akun kasir maksimal */
#define JUMLAH_HARI    7                         /* kolom matriks, Senin-Minggu (dipakai juga B, D) */
#define BATAS_STOK     5                         /* batas peringatan stok menipis */
#define MAX_STOK       1000                      /* stok atau jumlah beli maksimal (dipakai juga B) */
#define MAX_UANG       1000000000                /* batas total belanja dan uang bayar */
#define MAX_DISKON      10                       /* diskon maksimal dalam persen */
#define MIN_BAYAR_DISKON 1000000                  /* batas minimal total belanja untuk mendapat diskon */

#define FILE_BARANG    "barang.txt"              /* data barang */
#define FILE_PENJUALAN "penjualan.txt"           /* matriks penjualan */
#define FILE_MINGGU    "minggu_aktif.txt"        /* minggu yang sedang dicatat */
#define FILE_LAPORAN   "laporan_mingguan.txt"    /* file ekspor laporan */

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

/* ---------- Struct ---------- */
/* Struct Barang: data satu barang */
struct Barang {
    char kode[10];
    char nama[40];
    int harga;
    int stok;
};

struct Toko {
    struct Barang barang[MAX_BARANG];
    int jumlahBarang;
    int penjualan[MAX_BARANG][JUMLAH_HARI];   /* matriks: baris = barang, kolom = hari */
    int mingguAktif;                          /* nomor hari Senin minggu yang dicatat matriks, 0 = belum ada */
    struct Akun owner;
    struct Akun kasir[MAX_KASIR];
    int jumlahKasir;
};

//Modul B (Farez)
struct Transaksi {
  int idTransaksi;
  char kodeBarang[10];
  int jumlah;
  int total;
  int hari;
};

// Module C declaration
void menuLaporanMingguan(struct Toko *t);

//diah
struct Akun {
    char username[PANJANG_AKUN];
    char password[PANJANG_AKUN];
};

void bacaBaris(const char *pesan, char *hasil, int ukuran);              /* [Validasi input - Anggota 1] membaca satu baris ketikan */
int  bacaAngka(const char *pesan, int min, int max);                     /* [Validasi input - Anggota 1] membaca angka sesuai rentang, menolak huruf */
void bacaTeks(const char *pesan, char *hasil, int ukuran);               /* [Validasi input - Anggota 1] membaca teks yang tidak kosong dan tanpa ; */
void bacaKode(char *kode);                                               /* [Validasi input - Anggota 1] membaca kode barang lalu menjadikannya huruf besar */
int  bacaYaTidak(const char *pesan);                                     /* [Validasi input - Anggota 1] membaca jawaban y/n */

int  hariDalamBulan(int bulan, int tahun);                               /* [Tanggal, pendukung B/C/D - Anggota 2] jumlah hari dalam satu bulan */
int  tanggalValid(int d, int m, int y);                                  /* [Tanggal, pendukung B/C/D - Anggota 2] memeriksa apakah tanggal ada di kalender */
int  nomorHari(int d, int m, int y);                                     /* [Tanggal, pendukung B/C/D - Anggota 2] mengubah tanggal menjadi nomor urut hari */
int  hariKe(int nomor);                                                  /* [Tanggal, pendukung B/C/D - Anggota 2] mencari hari ke 1-7 (Senin-Minggu) */
int  awalMinggu(int nomor);                                              /* [Tanggal, pendukung B/C/D - Anggota 2] mencari hari Senin pada minggu itu */
void tanggalDariNomor(int nomor, int *d, int *m, int *y);                /* [Tanggal, pendukung B/C/D - Anggota 2] mengubah nomor urut kembali menjadi tanggal */
const char *namaHari(int hari);                                          /* [Tanggal, pendukung B/C/D - Anggota 2] mengubah angka 1-7 menjadi nama hari */
void bacaTanggal(int *d, int *m, int *y);                                /* [Tanggal, pendukung B/C/D - Anggota 2] meminta input tanggal sampai valid */

int  muatData(struct Toko *t);                                           /* [Modul D - Anggota 4] memuat semua data saat program dibuka */
int  simpanData(const struct Toko *t);                                   /* [Modul D - Anggota 4] menyimpan data ke file */
int  bacaRiwayat(FILE *f, struct Transaksi *tr);                         /* [Modul D - Anggota 4] membaca satu baris riwayat transaksi */
int  bacaTanggalTransaksi(FILE *f, int *id, int *nomor);                 /* [Modul D - Anggota 4] membaca satu baris tanggal transaksi */
int  idBerikutnya(void);

int  cariIndeks(const struct Toko *t, const char *kode);                 /* [Modul A - Anggota 1] mencari posisi barang berdasarkan kode */
void tampilBarang(const struct Toko *t, int dari, int sampai);           /* [Modul A - Anggota 1] menampilkan tabel barang */
void cariBarang(const struct Toko *t);                                   /* [Modul A - Anggota 1] mencari lalu menampilkan satu barang */
void menuBarang(struct Toko *t);   

void laporanMingguan(const struct Toko *t);

//Modul B, deklarasi tipe data transaksiPenjualan (Farez) 
void transaksiPenjualan(struct Toko *t, const char *kasir);

//------------------Hasil login---------------- (diah)
#define LOGIN_KELUAR   0                         //pilihan keluar
#define PERAN_OWNER    1                         //login sebagai owner
#define PERAN_KASIR    2                         //login sebagai kasir
#define LOGIN_GAGAL    3                         //login gagal

#endif
