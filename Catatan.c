/*
 * catatan.c
 * BAGIAN 4 - CRUD catatan pemakaian + sort/search dari sisi menu.
 */
#include <stdio.h>
#include <string.h>

/* CREATE: alur utama (pilih aplikasi -> durasi -> klasifikasi -> refleksi) */
void catatPemakaian(void)
{
    char tgl[11];
    printf("\n=== CATAT PEMAKAIAN APLIKASI ===\n");
    inputTanggal(tgl);

    do {
        if (jumlahLog >= MAX_LOG) { printf("  ! Kapasitas catatan penuh.\n"); return; }

        LogPemakaian l;
        memset(&l, 0, sizeof l);
        l.id = idLogBaru();
        l.idAkun = daftarAkun[akunAktif].id;
        snprintf(l.tanggal, sizeof l.tanggal, "%s", tgl);

        pilihAplikasi(l.aplikasi, sizeof l.aplikasi);
        l.durasi = bacaFloat("Durasi pemakaian (jam, contoh 1.5): ", 0.01f, 24.0f);

        snprintf(l.status, sizeof l.status, "%s", klasifikasi(l.durasi));
        printf("\n  Status: %s\n", l.status);
        if (l.durasi >= BATAS_DOOMSCROLLING)
            printf("  Kamu melewati batas %.0f jam sebanyak %.0f menit.\n",
                   BATAS_DOOMSCROLLING, (l.durasi - BATAS_DOOMSCROLLING) * 60);
        else
            printf("  Masih di bawah batas %.0f jam. Pertahankan!\n", BATAS_DOOMSCROLLING);

        printf("\nRefleksi: apa yang kamu rasakan/dapatkan setelah memakai %s?\n", l.aplikasi);
        bacaStringWajib("Refleksi: ", l.refleksi, sizeof l.refleksi);

        daftarLog[jumlahLog++] = l;
        simpanLog();
        printf("  Catatan tersimpan (ID %d).\n\n", l.id);
    } while (bacaYaTidak("Catat aplikasi lain di tanggal yang sama? (y/t): "));
}

/* READ: riwayat sesuai urutan input */
void lihatRiwayat(void)
{
    printf("\n=== RIWAYAT PEMAKAIAN ===\n\n");
    int n = ambilLogUser(kerja);
    if (n == 0) { printf("Belum ada catatan.\n"); return; }
    cetakTabel(stdout, kerja, n);

    if (bacaYaTidak("\nLihat detail (termasuk refleksi) sebuah catatan? (y/t): ")) {
        int id = bacaInt("Masukkan ID catatan: ", 1, 1000000);
        int idx = binarySearchLogId(id);                       /* binary search */
        if (idx < 0 || daftarLog[idx].idAkun != daftarAkun[akunAktif].id)
            printf("  ! Catatan dengan ID %d tidak ditemukan.\n", id);
        else
            cetakDetail(&daftarLog[idx]);
    }
}

/* SORT */
void urutkanRiwayat(void)
{
    printf("\n=== URUTKAN RIWAYAT ===\n");
    int n = ambilLogUser(kerja);
    if (n == 0) { printf("Belum ada catatan.\n"); return; }

    printf("1. Durasi terlama   -> tersingkat (Selection Sort)\n");
    printf("2. Durasi tersingkat -> terlama   (Selection Sort)\n");
    printf("3. Nama aplikasi A-Z              (Insertion Sort)\n");
    printf("4. Tanggal terbaru  -> terlama    (Bubble Sort)\n");
    printf("5. Tanggal terlama  -> terbaru    (Bubble Sort)\n");
    int p = bacaInt("Pilih [1-5]: ", 1, 5);

    switch (p) {
        case 1: selectionSortDurasi(kerja, n, 1); break;
        case 2: selectionSortDurasi(kerja, n, 0); break;
        case 3: insertionSortAplikasi(kerja, n);  break;
        case 4: bubbleSortTanggal(kerja, n, 1);   break;
        case 5: bubbleSortTanggal(kerja, n, 0);   break;
    }
    printf("\n");
    cetakTabel(stdout, kerja, n);
}

/* SEARCH */
void cariRiwayat(void)
{
    printf("\n=== CARI RIWAYAT ===\n");
    printf("1. Berdasarkan aplikasi (Linear Search)\n");
    printf("2. Berdasarkan tanggal  (Linear Search)\n");
    printf("3. Berdasarkan status   (Linear Search)\n");
    printf("4. Berdasarkan ID       (Binary Search)\n");
    int p = bacaInt("Pilih [1-4]: ", 1, 4);

    if (p == 4) {
        int id = bacaInt("Masukkan ID catatan: ", 1, 1000000);
        int idx = binarySearchLogId(id);
        if (idx < 0 || daftarLog[idx].idAkun != daftarAkun[akunAktif].id)
            printf("\n  Catatan dengan ID %d tidak ditemukan.\n", id);
        else {
            printf("\n  Ditemukan:");
            cetakDetail(&daftarLog[idx]);
        }
        return;
    }

    int n = ambilLogUser(kerja);
    int m = 0;
    char kunci[40];

    if (p == 1) {
        bacaStringWajib("Nama aplikasi (boleh sebagian): ", kunci, sizeof kunci);
        for (int i = 0; i < n; i++)
            if (mengandungIgnoreCase(kerja[i].aplikasi, kunci)) kerja[m++] = kerja[i];
    } else if (p == 2) {
        do {
            bacaStringWajib("Tanggal (YYYY-MM-DD): ", kunci, sizeof kunci);
            if (!tanggalValid(kunci)) printf("  ! Format tanggal salah.\n");
        } while (!tanggalValid(kunci));
        for (int i = 0; i < n; i++)
            if (strcmp(kerja[i].tanggal, kunci) == 0) kerja[m++] = kerja[i];
    } else {
        printf("1. %s\n2. %s\n", STATUS_DOOM, STATUS_AMAN);
        const char *target = (bacaInt("Pilih [1-2]: ", 1, 2) == 1) ? STATUS_DOOM : STATUS_AMAN;
        for (int i = 0; i < n; i++)
            if (strcmp(kerja[i].status, target) == 0) kerja[m++] = kerja[i];
    }

    printf("\n");
    if (m == 0) printf("Tidak ada catatan yang cocok.\n");
    else        cetakTabel(stdout, kerja, m);
}

/* Ambil indeks catatan milik akun aktif berdasarkan id input (binary search) */
static int pilihCatatanMilikSendiri(const char *aksi)
{
    int n = ambilLogUser(kerja);
    if (n == 0) { printf("\nBelum ada catatan.\n"); return -1; }
    printf("\n");
    cetakTabel(stdout, kerja, n);

    int id = bacaInt(aksi, 1, 1000000);
    int idx = binarySearchLogId(id);
    if (idx < 0 || daftarLog[idx].idAkun != daftarAkun[akunAktif].id) {
        printf("  ! Catatan dengan ID %d tidak ditemukan.\n", id);
        return -1;
    }
    return idx;
}

/* UPDATE */
void ubahCatatan(void)
{
    printf("\n=== UBAH CATATAN ===\n");
    int idx = pilihCatatanMilikSendiri("ID catatan yang diubah: ");
    if (idx < 0) return;

    LogPemakaian *l = &daftarLog[idx];
    cetakDetail(l);

    printf("\nBagian yang diubah:\n");
    printf("1. Aplikasi\n2. Durasi (status dihitung ulang)\n3. Tanggal\n4. Refleksi\n0. Batal\n");
    int p = bacaInt("Pilih [0-4]: ", 0, 4);

    switch (p) {
        case 1: pilihAplikasi(l->aplikasi, sizeof l->aplikasi); break;
        case 2:
            l->durasi = bacaFloat("Durasi baru (jam): ", 0.01f, 24.0f);
            snprintf(l->status, sizeof l->status, "%s", klasifikasi(l->durasi));
            break;
        case 3: inputTanggal(l->tanggal); break;
        case 4: bacaStringWajib("Refleksi baru: ", l->refleksi, sizeof l->refleksi); break;
        default: printf("  Dibatalkan.\n"); return;
    }
    simpanLog();
    printf("\n  Catatan berhasil diperbarui.");
    cetakDetail(l);
}

/* DELETE */
void hapusCatatan(void)
{
    printf("\n=== HAPUS CATATAN ===\n");
    int idx = pilihCatatanMilikSendiri("ID catatan yang dihapus: ");
    if (idx < 0) return;

    cetakDetail(&daftarLog[idx]);
    if (!bacaYaTidak("\nYakin hapus catatan ini? (y/t): ")) { printf("  Dibatalkan.\n"); return; }

    for (int i = idx; i < jumlahLog - 1; i++)       /* geser; urutan id tetap menaik */
        daftarLog[i] = daftarLog[i + 1];
    jumlahLog--;
    simpanLog();
    printf("  Catatan berhasil dihapus.\n");
}
