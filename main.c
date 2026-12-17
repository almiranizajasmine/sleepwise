/*
 * sleepwise.h
 * BAGIAN 1 - Fondasi: konstanta, struct, deklarasi variabel global, dan daftar prototype.
 * Header ini dipakai oleh SEMUA file .c lainnya.
 */
#ifndef SLEEPWISE_H
#define SLEEPWISE_H

#include <stdio.h>
#include <stddef.h>
#include <stdint.h>

/* ----------------------------- KONSTANTA ---------------------------------- */
#define MAX_AKUN            100
#define MAX_LOG             1000
#define JUMLAH_APP          6
#define BATAS_DOOMSCROLLING 1.0f          /* batas operasional: 1 jam */
#define FILE_AKUN           "akun.dat"
#define FILE_LOG            "log.dat"
#define FILE_LAPORAN        "laporan_sleepwise.txt"

#define STATUS_AMAN "Bukan DoomScrolling"
#define STATUS_DOOM "Termasuk DoomScrolling"

/* ------------------------------- STRUCT ----------------------------------- */

/* Data akun pengguna (variabel: data akun + tujuan) */
typedef struct {
    int      id;
    char     nama[50];
    char     email[60];
    uint32_t passHash;      /* kata sandi disimpan dalam bentuk hash */
    char     tujuan[120];
} Akun;

/* Catatan pemakaian aplikasi (variabel: aplikasi, durasi, status, refleksi) */
typedef struct {
    int   id;
    int   idAkun;           /* pemilik catatan */
    char  tanggal[11];      /* format YYYY-MM-DD */
    char  aplikasi[20];
    float durasi;           /* dalam jam (skala rasio) */
    char  status[30];       /* skala ordinal */
    char  refleksi[256];    /* jawaban terbuka (skala nominal) */
} LogPemakaian;

/* ------------------------- ARRAY OF STRUCT (GLOBAL) ------------------------ */
extern Akun         daftarAkun[MAX_AKUN];
extern int          jumlahAkun;
extern LogPemakaian daftarLog[MAX_LOG];   /* selalu terurut naik berdasarkan id */
extern int          jumlahLog;
extern LogPemakaian kerja[MAX_LOG];       /* salinan sementara untuk sort/search */
extern int          akunAktif;            /* indeks akun yang sedang login */
extern const char  *DAFTAR_APP[JUMLAH_APP];

/* ============================ PROTOTYPE ==================================== */

/* --- Bagian 1: utils.c --- */
void        bersihkanLayar(void);
void        bacaString(const char *prompt, char *buf, int size);
void        bacaStringWajib(const char *prompt, char *buf, int size);
int         bacaInt(const char *prompt, int min, int max);
float       bacaFloat(const char *prompt, float min, float max);
int         bacaYaTidak(const char *prompt);
void        tunggu(void);
void        garis(FILE *out, int panjang);
int         samaIgnoreCase(const char *a, const char *b);
int         mengandungIgnoreCase(const char *teks, const char *kunci);
void        tanggalHariIni(char *out);
int         tanggalValid(const char *s);
void        inputTanggal(char *out);
uint32_t    hashPassword(const char *s);
const char *klasifikasi(float durasi);

/* --- Bagian 2: globals.c, data_file.c, search.c, sort.c, tampilan.c --- */
void muatData(void);
void simpanAkun(void);
void simpanLog(void);
int  idAkunBaru(void);
int  idLogBaru(void);

int  cariAkunByEmail(const char *email);   /* Linear Search */
int  binarySearchLogId(int id);            /* Binary Search */

void selectionSortDurasi(LogPemakaian a[], int n, int menurun);
void insertionSortAplikasi(LogPemakaian a[], int n);
void bubbleSortTanggal(LogPemakaian a[], int n, int menurun);

int  ambilLogUser(LogPemakaian tujuan[]);
void cetakTabel(FILE *out, const LogPemakaian a[], int n);
void cetakDetail(const LogPemakaian *l);
void cetakAnalisis(FILE *out, const LogPemakaian a[], int n);

/* --- Bagian 3: akun.c, menu.c --- */
void setupProfil(void);
int  buatAkun(void);
int  login(void);
void menuProfil(void);
void menuAwal(void);

/* --- Bagian 4: catatan.c, laporan.c, main.c --- */
void catatPemakaian(void);
void lihatRiwayat(void);
void urutkanRiwayat(void);
void cariRiwayat(void);
void ubahCatatan(void);
void hapusCatatan(void);
void tampilAnalisis(void);
void eksporLaporan(void);

#endif /* SLEEPWISE_H */