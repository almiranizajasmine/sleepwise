/*
 * laporan.c
 * BAGIAN 4 - Analisis & refleksi kebiasaan, serta ekspor laporan ke file teks.
 */
#include <stdio.h>

/* ANALISIS & REFLEKSI */
void tampilAnalisis(void)
{
    printf("\n=== ANALISIS KEBIASAAN ===\n");
    printf("Tujuanmu: %s\n\n", daftarAkun[akunAktif].tujuan);
    int n = ambilLogUser(kerja);
    cetakAnalisis(stdout, kerja, n);
}

/* FILE PROCESSING: ekspor laporan ke file teks */
void eksporLaporan(void)
{
    int n = ambilLogUser(kerja);
    FILE *f = fopen(FILE_LAPORAN, "w");
    if (!f) { printf("  ! Gagal membuat %s\n", FILE_LAPORAN); return; }

    char today[11];
    tanggalHariIni(today);
    Akun *a = &daftarAkun[akunAktif];

    fprintf(f, "LAPORAN SLEEPWISE\n");
    fprintf(f, "Dibuat pada : %s\n", today);
    fprintf(f, "Nama        : %s\nEmail       : %s\nTujuan      : %s\n\n", a->nama, a->email, a->tujuan);
    cetakTabel(f, kerja, n);

    fprintf(f, "\nREFLEKSI\n");
    garis(f, 66);
    for (int i = 0; i < n; i++)
        fprintf(f, "[%d] %s - %s: %s\n", kerja[i].id, kerja[i].tanggal, kerja[i].aplikasi, kerja[i].refleksi);

    fprintf(f, "\nANALISIS\n");
    garis(f, 66);
    cetakAnalisis(f, kerja, n);
    fclose(f);
    printf("\n  Laporan berhasil disimpan ke %s\n", FILE_LAPORAN);
}
