/*
 * data_file.c
 * BAGIAN 2 - File processing (baca/tulis file biner) dan pembuatan ID baru.
 */

void muatData(void)
{
    FILE *f;

    jumlahAkun = 0;
    f = fopen(FILE_AKUN, "rb");
    if (f) {
        while (jumlahAkun < MAX_AKUN &&
               fread(&daftarAkun[jumlahAkun], sizeof(Akun), 1, f) == 1)
            jumlahAkun++;
        fclose(f);
    }

    jumlahLog = 0;
    f = fopen(FILE_LOG, "rb");
    if (f) {
        while (jumlahLog < MAX_LOG &&
               fread(&daftarLog[jumlahLog], sizeof(LogPemakaian), 1, f) == 1)
            jumlahLog++;
        fclose(f);
    }
}

void simpanAkun(void)
{
    FILE *f = fopen(FILE_AKUN, "wb");
    if (!f) { printf("  ! Gagal menyimpan %s\n", FILE_AKUN); return; }
    fwrite(daftarAkun, sizeof(Akun), (size_t)jumlahAkun, f);
    fclose(f);
}

void simpanLog(void)
{
    FILE *f = fopen(FILE_LOG, "wb");
    if (!f) { printf("  ! Gagal menyimpan %s\n", FILE_LOG); return; }
    fwrite(daftarLog, sizeof(LogPemakaian), (size_t)jumlahLog, f);
    fclose(f);
}

int idAkunBaru(void)
{
    int maks = 0;
    for (int i = 0; i < jumlahAkun; i++)
        if (daftarAkun[i].id > maks) maks = daftarAkun[i].id;
    return maks + 1;
}

int idLogBaru(void)
{
    return (jumlahLog > 0) ? daftarLog[jumlahLog - 1].id + 1 : 1;
}
