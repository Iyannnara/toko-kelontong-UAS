/// menu utama, login, dan akun kasir(Diah)
#include <stdio.h>
#include <string.h>
#include "toko.h"

//-----------Akun kasir yang diatur oleh owner-------------
//Fungsi cariKasir: mencari akun kasir
static int cariKasir(const struct Toko *t, const char *username)
{
    int i;

    for (i = 0; i < t->jumlahKasir; i++)
        if (strcmp(t->kasir[i].username, username) == 0)
            return i;
    return -1;
}

//Fungsi bacaAkunBaru: membaca username/password baru
static void bacaAkunBaru(const char *pesan, char *hasil, int minPanjang)
{
    while (1) {
        bacaTeks(pesan, hasil, PANJANG_AKUN);
        if (strchr(hasil, ' ') != NULL)
            printf("  Tidak boleh ada spasi.\n");
        else if ((int)strlen(hasil) < minPanjang)
            printf("  Minimal %d karakter.\n", minPanjang);
        else
            return;
    }
}

//Fungsi tambahKasir: membuat akun kasir
static void tambahKasir(struct Toko *t)
{
    struct Akun baru;
    char ulang[PANJANG_AKUN];

    if (t->jumlahKasir >= MAX_KASIR) {
        printf("Akun kasir sudah penuh (maksimal %d).\n", MAX_KASIR);
        return;
    }
    bacaAkunBaru("Username kasir  : ", baru.username, 1);
    if (strcmp(baru.username, t->owner.username) == 0 || cariKasir(t, baru.username) != -1) {
        printf("Username sudah dipakai.\n");
        return;
    }
    bacaAkunBaru("Password        : ", baru.password, MIN_PASSWORD);
    bacaAkunBaru("Ulangi password : ", ulang, 1);
    if (strcmp(baru.password, ulang) != 0) {
        printf("Password tidak sama. Akun tidak dibuat.\n");
        return;
    }
    t->kasir[t->jumlahKasir] = baru;
    t->jumlahKasir++;
    if (simpanData(t))
        printf("Akun kasir %s berhasil dibuat.\n", baru.username);
}

//Fungsi tampilKasir: menampilkan daftar kasir
static void tampilKasir(const struct Toko *t)
{
    int i;

    if (t->jumlahKasir == 0)
        printf("Belum ada akun kasir.\n");
    for (i = 0; i < t->jumlahKasir; i++)
        printf("%2d. %s\n", i + 1, t->kasir[i].username);
}

//Fungsi hapusKasir: menghapus akun kasir
static void hapusKasir(struct Toko *t)
{
    char username[PANJANG_AKUN];
    int i, idx;

    bacaTeks("Username kasir yang dihapus : ", username, sizeof(username));
    idx = cariKasir(t, username);
    if (idx == -1) {
        printf("Akun tidak ditemukan.\n");
        return;
    }
    if (!bacaYaTidak("Yakin dihapus? (y/n): "))
        return;
    for (i = idx; i < t->jumlahKasir - 1; i++)      //geser akun di belakangnya ke depan
        t->kasir[i] = t->kasir[i + 1];
    t->jumlahKasir--;
    if (simpanData(t))
        printf("Akun dihapus.\n");
}

//Fungsi menuAkun: submenu akun kasir
static void menuAkun(struct Toko *t)
{
    int pilihan;

    do {
        printf("\n--- KELOLA AKUN KASIR ---\n");
        printf("1. Buat akun kasir\n2. Daftar akun kasir\n3. Hapus akun kasir\n0. Kembali\n");
        pilihan = bacaAngka("Pilih: ", 0, 3);
        switch (pilihan) {
        case 1: tambahKasir(t); break;
        case 2: tampilKasir(t); break;
        case 3: hapusKasir(t); break;
        }
    } while (pilihan != 0);
}

// --------------Login------------------
//Fungsi login: memeriksa username dan password
static int login(const struct Toko *t, char *pengguna)
{
    char user[PANJANG_AKUN], pass[PANJANG_AKUN];
    int percobaan, i;

    printf("\n===== TOKO SEJAHTERA =====\n1. Login\n0. Keluar\n");
    if (bacaAngka("Pilih: ", 0, 1) == 0)
        return LOGIN_KELUAR;

    for (percobaan = 1; percobaan <= 3; percobaan++) {
        bacaBaris("Username : ", user, sizeof(user));
        bacaBaris("Password : ", pass, sizeof(pass));

        if (strcmp(user, t->owner.username) == 0 && strcmp(pass, t->owner.password) == 0) {
            strcpy(pengguna, user);
            return PERAN_OWNER;
        }
        i = cariKasir(t, user);
        if (i != -1 && strcmp(pass, t->kasir[i].password) == 0) {
            strcpy(pengguna, user);
            return PERAN_KASIR;
        }
        printf("Username atau password salah (%d dari 3).\n", percobaan);
    }
    printf("Terlalu banyak percobaan gagal.\n");
    return LOGIN_GAGAL;
}

// ----------Menu sesuai akun----------
//Fungsi menuOwner: menu untuk owner
static void menuOwner(struct Toko *t, const char *pengguna)
{
    int pilihan;

    do {
        printf("\n===== MENU OWNER (%s) =====\n", pengguna);
        printf("1. Kelola Barang (tambah, tampil, cari, ubah)\n");
        printf("2. Kelola Akun Kasir\n");
        printf("3. Laporan Mingguan\n");
        printf("4. Simpan Data\n");
        printf("0. Logout\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 4);

        switch (pilihan) {
        case 1:     //Kelola Barang
            menuBarang(t);
            simpanData(t);
            break;
        case 2:
            menuAkun(t);
            break;
        case 3:     //Laporan Mingguan
            menuLaporanMingguan(t);
            break;
        case 4:     //Simpan Data
            if (simpanData(t)) {
                printf("Data tersimpan.\n");
            }
            break;
        }
    } while (pilihan != 0);
}

//Fungsi menuKasir: menu untuk kasir
static void menuKasir(struct Toko *t, const char *pengguna)
{
    int pilihan;

    do {
        printf("\n===== MENU KASIR (%s) =====\n", pengguna);
        printf("1. Kelola Barang (tambah, tampil, cari, ubah)\n");
        printf("2. Transaksi Penjualan\n");
        printf("3. Laporan Mingguan\n");
        printf("4. Simpan Data\n");
        printf("0. Keluar (simpan otomatis)\n");
        pilihan = bacaAngka("Pilih menu: ", 0, 4);

        switch (pilihan) {
        case 1:     //Kelola Barang
            menuBarang(t);
            simpanData(t);
            break;
        case 2:     //Transaksi Penjualan
            transaksiPenjualan(t, pengguna);
            break;
        case 3:     //Laporan Mingguan
            menuLaporanMingguan(t);
            break;
        case 4:     //Simpan Data
            if (simpanData(t)) {
                printf("Data tersimpan.\n");
            }
            break;
        }
    } while (pilihan != 0);
}

//Fungsi main: titik awal program
int main(void)
{
    struct Toko toko;                               //seluruh data program
    char pengguna[PANJANG_AKUN];
    int peran;

    if (!muatData(&toko)) {
        printf("File data rusak. Periksa file .txt di folder program.\n");
        return 1;
    }

    do {
        peran = login(&toko, pengguna);
        if (peran == PERAN_OWNER)
            menuOwner(&toko, pengguna);
        else if (peran == PERAN_KASIR)
            menuKasir(&toko, pengguna);
        if (peran == PERAN_OWNER || peran == PERAN_KASIR)
            simpanData(&toko);                      //simpan otomatis saat logout
    } while (peran != LOGIN_KELUAR);

    printf("Terima kasih.\n");
    return 0;
}
