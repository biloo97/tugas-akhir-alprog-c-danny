# Pelacak Nilai: "UAS Minimal Berapa Biar Aku Dapat A?"

Nama / Kelas: Danny Magalih Abielo Wudd / MKB 1A

Tugas Akhir Individu, Algoritma dan Pemrograman

## Ringkasan masalah dan solusi

Mahasiswa MKB UPI Kampus Purwakarta sulit menentukan mata kuliah mana yang harus dipelajari lebih dulu menjelang UAS, karena bobot komponen nilai tiap mata kuliah berbeda dan perhitungannya manual. Program terminal ini menerima bobot dan nilai komponen tiap mata kuliah, lalu menghitung nilai UAS minimal yang dibutuhkan untuk mencapai target (batas nilai A) dan mengurutkan mata kuliah dari yang paling mendesak.

Calon pengguna: Mahasiswa MKB UPI Kampus Purwakarta.

Batasan: tidak ada penyimpanan file dan GUI; batas nilai A diisi pengguna; maksimal 20 mata kuliah dan 10 komponen per mata kuliah.

## Fitur dan pemetaan konsep

Semua kode ada di `src/main.c`.

| Fitur / konsep | Lokasi (fungsi di `src/main.c`) |
|---|---|
| Fungsi buatan sendiri (lebih dari 4) | `bacaAngka`, `bacaTeks`, `hitung`, `tambahMatkul`, `isiNilai`, `tampilData`, `urutkanMatkul`, `cariMatkul`, dan lainnya |
| Array of struct | `struct Komponen`, `struct Matkul`, dan array `daftar[MAKS_MATKUL]` |
| Tambah data | `tambahMatkul` |
| Isi / ubah nilai | `isiNilai` |
| Pengolahan data yang bermakna (nilai sementara dan UAS minimal) | `hitung` |
| Tampilkan data | `tampilData`, `cetakBaris` |
| Sorting (insertion sort, menurun menurut nilai yang dibutuhkan) | `urutkanMatkul` |
| Searching (sequential search berdasarkan nama) | `cariMatkul` |
| Validasi masukan | `bacaAngka`, `bacaTeks`, serta pemeriksaan di `tambahMatkul` dan fungsi menu |
| Menu berulang sampai keluar | `main` |

## Compiler dan cara menjalankan

Lingkungan pengujian: gcc, dijalankan di terminal.

```
gcc src/main.c -o pelacak
./pelacak
```

Di Windows jalankan `pelacak.exe`. Untuk menguji kondisi tanpa data contoh: `gcc -DTANPA_CONTOH src/main.c -o pelacak`.

## Contoh penggunaan

Program dimulai dengan 6 data contoh yang sesuai mata kuliah semester ini (Pendidikan Pancasila 2 sks, Pendidikan Agama Islam 2 sks, Algoritma dan Pemrograman 4 sks, Rangkaian Listrik 4 sks, Elektronika 4 sks, Matematika Teknik 4 sks). Bobot dan nilainya hanya data simulasi. Memilih menu 3 (tampilkan data) menghasilkan:

```
No  Mata kuliah                    SKS  Target  Sementara Yang dibutuhkan
1   Pendidikan Pancasila           2    80.0    82.30     Nilai sudah lengkap
2   Pendidikan Agama Islam         2    80.0    62.40     UAS minimal 58.7
3   Algoritma dan Pemrograman      4    80.0    52.50     UAS minimal 68.8
4   Rangkaian Listrik              4    80.0    38.00     Tidak mungkin (butuh 140.0)
5   Elektronika                    4    80.0    46.50     UAS minimal 83.8
6   Matematika Teknik              4    80.0    50.60     UAS minimal 98.0
```

Menu 4 mengurutkan data dari yang paling mendesak, menu 5 mencari mata kuliah berdasarkan nama, dan menu 2 mengisi nilai komponen (misalnya setelah UAS keluar).

## Dokumen

- [Usulan masalah](docs/usulan-masalah.md)
- [Rancangan dan pseudocode](docs/rancangan.md)
- [Laporan](docs/laporan.md)
- [Pengujian](docs/pengujian.md)
- [Catatan proses](docs/catatan-proses.md)
- [Penggunaan AI](docs/penggunaan-ai.md)

## Video presentasi

[https://drive.google.com/drive/folders/16noGHJoNAybjWgDpADHz-Az_L2uuYJ0G]

## Keterbatasan dan sumber

- Data hilang saat program ditutup (belum ada penyimpanan file).
- Input menu desimal seperti `2.5` dibulatkan ke bawah.
- Kode hanya memakai pustaka standar C (`stdio.h`, `stdlib.h`, `string.h`, `ctype.h`). Bantuan AI dalam pembuatan proyek ini dijelaskan di `docs/penggunaan-ai.md`.
