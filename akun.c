/*
 * akun.c
 * BAGIAN 3 - Manajemen akun: buat akun, login, profil, ubah, ganti sandi, hapus akun.
 */
#include <stdio.h>
#include <string.h>
#include "sleepwise.h"

static int emailValid(const char *e)
{
    const char *at = strchr(e, '@');
    if (!at || at == e || strchr(e, ' ')) return 0;
    const char *dot = strchr(at, '.');
    return dot && dot > at + 1 && *(dot + 1) != '\0';
}

/* Setup profil dan tujuan (ada di flowchart) */
void setupProfil(void)
{
    Akun *a = &daftarAkun[akunAktif];
    printf("\n=== SETUP PROFIL & TUJUAN ===\n");
    printf("Apa tujuan utamamu memakai SleepWise?\n");
    printf("  1. Tidur lebih awal\n");
    printf("  2. Mengurangi waktu layar (screen time)\n");
    printf("  3. Lebih fokus saat belajar\n");
    printf("  4. Tujuan lainnya (tulis sendiri)\n");
    int p = bacaInt("Pilih [1-4]: ", 1, 4);
    switch (p) {
        case 1: snprintf(a->tujuan, sizeof a->tujuan, "%s", "Tidur lebih awal"); break;
        case 2: snprintf(a->tujuan, sizeof a->tujuan, "%s", "Mengurangi waktu layar"); break;
        case 3: snprintf(a->tujuan, sizeof a->tujuan, "%s", "Lebih fokus saat belajar"); break;
        default: bacaStringWajib("Tuliskan tujuanmu: ", a->tujuan, sizeof a->tujuan);
    }
    simpanAkun();
    printf("  Tujuan tersimpan: %s\n", a->tujuan);
}

/* CREATE akun */
int buatAkun(void)
{
    if (jumlahAkun >= MAX_AKUN) { printf("  ! Kapasitas akun penuh.\n"); tunggu(); return 0; }

    Akun baru;
    char pass[40], pass2[40];
    memset(&baru, 0, sizeof baru);

    printf("\n=== BUAT AKUN ===\n");
    bacaStringWajib("Nama lengkap : ", baru.nama, sizeof baru.nama);

    while (1) {
        bacaStringWajib("Email        : ", baru.email, sizeof baru.email);
        if (!emailValid(baru.email))               printf("  ! Format email tidak valid.\n");
        else if (cariAkunByEmail(baru.email) >= 0) printf("  ! Email sudah terdaftar.\n");
        else break;
    }

    while (1) {
        bacaStringWajib("Kata sandi (min 6 karakter): ", pass, sizeof pass);
        if (strlen(pass) < 6) { printf("  ! Kata sandi minimal 6 karakter.\n"); continue; }
        bacaStringWajib("Ulangi kata sandi          : ", pass2, sizeof pass2);
        if (strcmp(pass, pass2) != 0) { printf("  ! Kata sandi tidak sama.\n"); continue; }
        break;
    }

    baru.id = idAkunBaru();
    baru.passHash = hashPassword(pass);
    baru.tujuan[0] = '\0';

    daftarAkun[jumlahAkun] = baru;
    akunAktif = jumlahAkun;
    jumlahAkun++;
    simpanAkun();

    printf("\n  Akun berhasil dibuat. Selamat datang, %s!\n", baru.nama);
    return 1;
}

/* LOGIN (dengan pengulangan jika email/kata sandi salah) */
int login(void)
{
    char email[60], pass[40];
    printf("\n=== LOGIN ===\n(ketik 0 pada email untuk kembali)\n");
    while (1) {
        bacaStringWajib("Email      : ", email, sizeof email);
        if (strcmp(email, "0") == 0) return 0;
        bacaStringWajib("Kata sandi : ", pass, sizeof pass);

        int idx = cariAkunByEmail(email);
        if (idx >= 0 && daftarAkun[idx].passHash == hashPassword(pass)) {
            akunAktif = idx;
            printf("\n  Selamat datang kembali, %s!\n", daftarAkun[idx].nama);
            return 1;
        }
        printf("  ! Email/kata sandi salah. Coba lagi.\n\n");
    }
}

/* UPDATE akun */
static void ubahNama(void)
{
    bacaStringWajib("Nama baru: ", daftarAkun[akunAktif].nama, sizeof daftarAkun[akunAktif].nama);
    simpanAkun();
    printf("  Nama berhasil diubah.\n");
}

static void ubahTujuan(void)
{
    setupProfil();
}

static void gantiPassword(void)
{
    char lama[40], baru[40];
    bacaStringWajib("Kata sandi lama : ", lama, sizeof lama);
    if (hashPassword(lama) != daftarAkun[akunAktif].passHash) {
        printf("  ! Kata sandi lama salah.\n");
        return;
    }
    do {
        bacaStringWajib("Kata sandi baru (min 6 karakter): ", baru, sizeof baru);
        if (strlen(baru) < 6) printf("  ! Minimal 6 karakter.\n");
    } while (strlen(baru) < 6);
    daftarAkun[akunAktif].passHash = hashPassword(baru);
    simpanAkun();
    printf("  Kata sandi berhasil diganti.\n");
}

/* DELETE akun (beserta seluruh catatannya) */
static void hapusAkun(void)
{
    char pass[40];
    printf("\n  PERINGATAN: akun dan seluruh riwayat pemakaianmu akan dihapus permanen.\n");
    bacaStringWajib("Masukkan kata sandi untuk konfirmasi: ", pass, sizeof pass);
    if (hashPassword(pass) != daftarAkun[akunAktif].passHash) {
        printf("  ! Kata sandi salah. Penghapusan dibatalkan.\n");
        return;
    }
    if (!bacaYaTidak("Yakin hapus akun? (y/t): ")) { printf("  Dibatalkan.\n"); return; }

    int idAkun = daftarAkun[akunAktif].id;

    int m = 0;                                  /* hapus semua log milik akun */
    for (int i = 0; i < jumlahLog; i++)
        if (daftarLog[i].idAkun != idAkun) daftarLog[m++] = daftarLog[i];
    jumlahLog = m;

    for (int i = akunAktif; i < jumlahAkun - 1; i++)   /* geser array akun */
        daftarAkun[i] = daftarAkun[i + 1];
    jumlahAkun--;

    simpanAkun();
    simpanLog();
    akunAktif = -1;
    printf("  Akun berhasil dihapus.\n");
}

void menuProfil(void)
{
    int pil;
    do {
        bersihkanLayar();
        Akun *a = &daftarAkun[akunAktif];
        printf("=== PROFIL AKUN ===\n");
        printf("Nama   : %s\nEmail  : %s\nTujuan : %s\n\n", a->nama, a->email, a->tujuan);
        printf("1. Ubah nama\n2. Ubah tujuan\n3. Ganti kata sandi\n4. Hapus akun\n0. Kembali\n");
        pil = bacaInt("Pilih [0-4]: ", 0, 4);
        switch (pil) {
            case 1: ubahNama();      break;
            case 2: ubahTujuan();    break;
            case 3: gantiPassword(); break;
            case 4: hapusAkun();     break;
        }
        if (pil != 0) tunggu();
    } while (pil != 0 && akunAktif >= 0);
}
