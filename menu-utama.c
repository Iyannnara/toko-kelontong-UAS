///kasir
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
        case 1:     ///Menu Utama 1: Kelola Barang
            menuBarang(t);
            simpanData(t);
            break;
        case 2:     ///Menu Utama 2: Transaksi Penjualan
            transaksiPenjualan(t, pengguna);
            break;
        case 3:     ///Menu Utama 3: Laporan Mingguan
            laporanMingguan(t);
            break;
        case 4:     ///Menu Utama 4: Simpan Data
            if (simpanData(t)) {
                printf("Data tersimpan.\n");
            }
            break;
        }
    } while (pilihan != 0);
}

///owner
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
        case 1:     ///Menu Utama 1: Kelola Barang
            menuBarang(t);
            simpanData(t);
            break;
        case 2:
            menuAkun(t);
            break;
        case 3:     /// Menu Utama 3: Laporan Mingguan
            laporanMingguan(t);
            break;
        case 4:     /// Menu Utama 4: Simpan Data
            if (simpanData(t)) {
                printf("Data tersimpan.\n");
            }
            break;
        }
    } while (pilihan != 0);
}
