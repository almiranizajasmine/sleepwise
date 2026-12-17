[README.md](https://github.com/user-attachments/files/36505180/README.md)
# SleepWise - Pantau Doomscrolling, Jaga Tidur

Program C (CLI) untuk mencatat pemakaian aplikasi media sosial, mengklasifikasi
doomscrolling (batas 1 jam), dan membuat analisis + refleksi kebiasaan.

## Cara compile & jalankan
```bash
make
./sleepwise        # Windows: sleepwise.exe
```

## Pembagian tugas (4 orang)

| Bagian | Anggota | File | Isi | ± Baris |
|---|---|---|---|---|
| 1 | Anggota 1 | `sleepwise.h`, `utils.c` | Konstanta, struct, prototype; utilitas input, validasi tanggal, hash password, klasifikasi | 276 |
| 2 | Anggota 2 | `globals.c`, `data_file.c`, `search.c`, `sort.c`, `tampilan.c` | Variabel global, file processing, Linear & Binary Search, Selection/Insertion/Bubble Sort, tampilan tabel & analisis | 244 |
| 3 | Anggota 3 | `akun.c`, `menu.c` | Buat akun, login, profil, ubah/hapus akun, menu utama & menu awal | 250 |
| 4 | Anggota 4 | `catatan.c`, `laporan.c`, `main.c` | CRUD catatan pemakaian, sort/search dari menu, analisis, ekspor laporan, `main()` | 262 |

`Makefile` dan `README.md` boleh dikerjakan/di-commit bareng (mis. oleh Anggota 1).

## Saran alur Git
1. Satu orang membuat repo kosong dan menambahkan semua anggota sebagai collaborator.
2. Tiap anggota membuat branch sendiri: `git checkout -b bagian-1` (dst).
3. Commit hanya file bagiannya, mis. `git add akun.c menu.c && git commit -m "Tambah modul akun dan menu"`.
4. Push lalu buka Pull Request ke `main`. Merge urut Bagian 1 -> 2 -> 3 -> 4.
