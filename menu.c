/*
 * menu.c
 * BAGIAN 3 - Menu utama, menu awal (login/buat akun), dan banner.
 */
#include <stdio.h>
#include "sleepwise.h"

static void banner(void)
{
    printf("==============================================\n");
    printf("   SLEEPWISE - Pantau Doomscrolling, Jaga Tidur\n");
    printf("==============================================\n");
}

static void menuUtama(void)
{
    if (daftarAkun[akunAktif].tujuan[0] == '\0') {   /* pengguna baru: setup profil */
        setupProfil();
        tunggu();
    }

    int pil;
    do {
        bersihkanLayar();
        banner();
        printf("Halo, %s | Tujuan: %s\n\n", daftarAkun[akunAktif].nama, daftarAkun[akunAktif].tujuan);
        printf(" 1. Catat pemakaian hari ini      (Create)\n");
        printf(" 2. Lihat riwayat                 (Read)\n");
        printf(" 3. Urutkan riwayat               (Sort)\n");
        printf(" 4. Cari riwayat                  (Search)\n");
        printf(" 5. Ubah catatan                  (Update)\n");
        printf(" 6. Hapus catatan                 (Delete)\n");
        printf(" 7. Analisis & refleksi kebiasaan\n");
        printf(" 8. Profil akun\n");
        printf(" 9. Ekspor laporan ke file .txt\n");
        printf(" 0. Logout\n");
        pil = bacaInt("Pilih [0-9]: ", 0, 9);

        switch (pil) {
            case 1: catatPemakaian();  break;
            case 2: lihatRiwayat();    break;
            case 3: urutkanRiwayat();  break;
            case 4: cariRiwayat();     break;
            case 5: ubahCatatan();     break;
            case 6: hapusCatatan();    break;
            case 7: tampilAnalisis();  break;
            case 8: menuProfil();      break;
            case 9: eksporLaporan();   break;
        }
        if (pil != 0 && pil != 8) tunggu();
    } while (pil != 0 && akunAktif >= 0);

    akunAktif = -1;
}

void menuAwal(void)
{
    int pil;
    do {
        bersihkanLayar();
        banner();
        printf("Selamat datang di SleepWise!\n\n");
        printf("1. Login\n2. Buat akun\n0. Keluar\n");
        pil = bacaInt("Pilih [0-2]: ", 0, 2);

        if (pil == 1) {
            if (login()) { tunggu(); menuUtama(); }
        } else if (pil == 2) {
            if (buatAkun()) { tunggu(); menuUtama(); }
            else tunggu();
        }
    } while (pil != 0);

    printf("\nTerima kasih sudah memakai SleepWise. Tidur yang cukup, ya!\n");
}
