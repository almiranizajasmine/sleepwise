
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#include "sleepwise.h"

void bersihkanLayar(void)
{
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void keluarEOF(void)
{
    printf("\nInput berakhir. Program ditutup.\n");
    exit(0);
}

static void trim(char *s)
{
    size_t len = strlen(s), awal = 0;
    while (len > 0 && isspace((unsigned char)s[len - 1])) s[--len] = '\0';
    while (s[awal] && isspace((unsigned char)s[awal])) awal++;
    if (awal > 0) memmove(s, s + awal, strlen(s + awal) + 1);
}

void bacaString(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    if (fgets(buf, size, stdin) == NULL) keluarEOF();
    size_t n = strlen(buf);
    if (n > 0 && buf[n - 1] == '\n') {
        buf[n - 1] = '\0';
    } else {                                   /* buang sisa input yang kepanjangan */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) { }
    }
    trim(buf);
}

void bacaStringWajib(const char *prompt, char *buf, int size)
{
    do {
        bacaString(prompt, buf, size);
        if (buf[0] == '\0') printf("  ! Tidak boleh kosong.\n");
    } while (buf[0] == '\0');
}

int bacaInt(const char *prompt, int min, int max)
{
    char buf[32], *end;
    while (1) {
        bacaString(prompt, buf, sizeof buf);
        long v = strtol(buf, &end, 10);
        if (end != buf && *end == '\0' && v >= min && v <= max) return (int)v;
        printf("  ! Masukkan angka antara %d - %d.\n", min, max);
    }
}

float bacaFloat(const char *prompt, float min, float max)
{
    char buf[32], *end;
    while (1) {
        bacaString(prompt, buf, sizeof buf);
        for (char *p = buf; *p; p++) if (*p == ',') *p = '.';   /* 1,5 -> 1.5 */
        double v = strtod(buf, &end);
        if (end != buf && *end == '\0' && v >= min && v <= max) return (float)v;
        printf("  ! Masukkan angka desimal antara %.2f - %.2f (satuan jam).\n", min, max);
    }
}

int bacaYaTidak(const char *prompt)
{
    char buf[8];
    while (1) {
        bacaString(prompt, buf, sizeof buf);
        if (buf[0] == 'y' || buf[0] == 'Y') return 1;
        if (buf[0] == 't' || buf[0] == 'T' || buf[0] == 'n' || buf[0] == 'N') return 0;
        printf("  ! Jawab dengan y (ya) atau t (tidak).\n");
    }
}

void tunggu(void)
{
    char buf[8];
    printf("\nTekan Enter untuk lanjut...");
    if (fgets(buf, sizeof buf, stdin) == NULL) keluarEOF();
}

void garis(FILE *out, int panjang)
{
    for (int i = 0; i < panjang; i++) fputc('-', out);
    fputc('\n', out);
}

int samaIgnoreCase(const char *a, const char *b)
{
    while (*a && *b) {
        if (tolower((unsigned char)*a) != tolower((unsigned char)*b)) return 0;
        a++; b++;
    }
    return *a == '\0' && *b == '\0';
}

int mengandungIgnoreCase(const char *teks, const char *kunci)
{
    size_t lt = strlen(teks), lk = strlen(kunci);
    if (lk == 0) return 1;
    for (size_t i = 0; i + lk <= lt; i++) {
        size_t j = 0;
        while (j < lk && tolower((unsigned char)teks[i + j]) == tolower((unsigned char)kunci[j])) j++;
        if (j == lk) return 1;
    }
    return 0;
}

void tanggalHariIni(char *out)
{
    time_t t = time(NULL);
    strftime(out, 11, "%Y-%m-%d", localtime(&t));
}

int tanggalValid(const char *s)
{
    if (strlen(s) != 10 || s[4] != '-' || s[7] != '-') return 0;
    for (int i = 0; i < 10; i++) {
        if (i == 4 || i == 7) continue;
        if (!isdigit((unsigned char)s[i])) return 0;
    }
    int bulan = atoi(s + 5), hari = atoi(s + 8);
    return bulan >= 1 && bulan <= 12 && hari >= 1 && hari <= 31;
}

void inputTanggal(char *out)
{
    char buf[32], hariIni[11];
    tanggalHariIni(hariIni);
    while (1) {
        bacaString("Tanggal (YYYY-MM-DD, Enter = hari ini): ", buf, sizeof buf);
        if (buf[0] == '\0') { strcpy(out, hariIni); return; }
        if (tanggalValid(buf)) { strcpy(out, buf); return; }
        printf("  ! Format tanggal salah. Contoh: %s\n", hariIni);
    }
}

uint32_t hashPassword(const char *s)          /* djb2 (untuk pembelajaran) */
{
    uint32_t h = 5381;
    int c;
    while ((c = (unsigned char)*s++)) h = ((h << 5) + h) + (uint32_t)c;
    return h;
}

const char *klasifikasi(float durasi)         /* status doomscrolling */
{
    return (durasi >= BATAS_DOOMSCROLLING) ? STATUS_DOOM : STATUS_AMAN;
}