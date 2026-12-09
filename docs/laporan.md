# Laporan Akhir: Pelacak Nilai "UAS Minimal Berapa Biar Aku Dapat A?"

Nama / Kelas: Danny Magalih Abielo Wudd / MKB 1A

Mata kuliah: Algoritma dan Pemrograman

## 1. Analisis masalah

Mahasiswa MKB UPI Kampus Purwakarta mengikuti beberapa mata kuliah sekaligus, dan setiap mata kuliah memiliki bobot komponen yang berbeda (misalnya tugas, kuis, UTS, dan UAS dengan persentase masing-masing). Menjelang UAS sebagian nilai sudah keluar, tetapi mahasiswa sulit menentukan mata kuliah mana yang nilainya paling kurang dan berapa nilai UAS yang dibutuhkan agar target tercapai. Selama ini perhitungannya dilakukan manual di kalkulator atau catatan HP dan harus diulang setiap ada nilai baru.

Bukti tahap empathize. Pada 2 Desember 2026 saya mewawancarai "Mahasiswa A" (mahasiswa MKB angkatan 2026, identitas dianonimkan). Ia mengaku kesulitan menentukan mata kuliah mana yang harus dipelajari lebih dulu untuk UAS karena bingung mata kuliah mana yang nilainya paling kurang. Dari sini disimpulkan bahwa kebutuhan utamanya adalah informasi prioritas.

## 2. Solusi dan batasan

Program terminal berbahasa C ini menerima mata kuliah, bobot tiap komponen, target nilai, dan nilai komponen yang sudah keluar. Program lalu menghitung nilai sementara dan nilai minimal yang dibutuhkan pada komponen yang belum keluar (UAS minimal). Hasilnya dapat diurutkan sehingga mata kuliah yang paling mendesak muncul paling atas, dan mata kuliah dapat dicari berdasarkan nama.

Batasan program:
- Tidak menyimpan data ke file, tidak memakai GUI, dan tidak memerlukan internet.
- Batas nilai A diisi pengguna sendiri, program tidak memuat aturan konversi nilai resmi.
- Kapasitas maksimal 20 mata kuliah dan 10 komponen per mata kuliah.
- Bila lebih dari satu komponen belum terisi, program menghitung satu nilai rata-rata minimal untuk semua komponen yang tersisa.

## 3. Algoritma

Menghitung nilai yang dibutuhkan (fungsi `hitung`). Untuk setiap komponen yang sudah terisi, kontribusinya adalah bobot × nilai / 100 dan dijumlahkan menjadi nilai sementara. Bobot komponen yang belum terisi dijumlahkan menjadi bobot sisa. Nilai yang dibutuhkan adalah:

```
perlu = (target - nilaiSementara) * 100 / bobotSisa
```

Bila hasilnya negatif, nilainya dibuat 0 (target sudah pasti tercapai). Bila hasilnya lebih dari 100, status menjadi "tidak mungkin". Bila bobot sisa 0, status menjadi "nilai sudah lengkap".

Contoh: Elektronika (target 80) dengan Tugas 20% nilai 85, Kuis 10% nilai 70, dan UTS 30% nilai 75 menghasilkan nilai sementara 17 + 7 + 22.5 = 46.5. UAS bobot 40% sehingga UAS minimal = (80 − 46.5) × 100 / 40 = 83.75.

Alur program. Program memuat 6 data contoh (mata kuliah semester ini dengan nilai simulasi), lalu menampilkan menu berulang (tambah, isi nilai, tampilkan, urutkan, cari, keluar) sampai pengguna memilih keluar. Setiap masukan diperiksa oleh fungsi `bacaAngka` dan `bacaTeks` sebelum dipakai.

## 4. Rancangan data

Data disimpan dalam array of struct, sesuai entitas masalah:

- `struct Komponen`: nama, bobot (persen), nilai, dan penanda terisi atau belum.
- `struct Matkul`: nama, sks, target, jumlah komponen, array `Komponen` (maksimal 10), nilai sementara, nilai yang dibutuhkan, dan status.
- `struct Matkul daftar[20]` menampung seluruh mata kuliah, dengan variabel `jumlah` sebagai banyak data yang terisi.

## 5. Pembagian fungsi

| Fungsi | Tanggung jawab |
|---|---|
| `bacaAngka`, `bacaTeks` | Membaca masukan dan memvalidasinya (bukan angka, di luar rentang, kosong) |
| `tambahMatkul` | Menambah mata kuliah dan memastikan total bobot 100% dan kapasitas belum penuh |
| `isiNilai` | Mengisi atau mengubah nilai satu komponen lalu menghitung ulang |
| `hitung` | Menghitung nilai sementara, nilai yang dibutuhkan, dan status |
| `tampilData`, `cetakBaris` | Menampilkan data dalam bentuk tabel |
| `urutkanMatkul` | Mengurutkan dengan insertion sort |
| `cariMatkul`, `kecilkan` | Mencari nama dengan sequential search yang tidak peka huruf besar/kecil |
| `dataContoh`, `setMatkul`, `setKomponen` | Mengisi 6 data contoh |

## 6. Pemilihan algoritma sorting dan searching

Sorting: insertion sort, menurun menurut nilai yang dibutuhkan. Mata kuliah dengan nilai yang dibutuhkan paling besar berarti paling sulit dan paling mendesak, sehingga ditaruh paling atas. Mata kuliah yang tidak mungkin dicapai (lebih dari 100) otomatis berada di awal, dan yang sudah lengkap (nilai −1) berada di akhir. Insertion sort dipilih karena datanya kecil (maksimal 20), mudah dijelaskan, stabil, dan cepat bila data sudah hampir terurut, misalnya setelah satu nilai diubah. Pada kasus terburuk waktunya O(n²), tetapi dengan n ≤ 20 hal ini tidak berpengaruh.

Searching: sequential search berdasarkan nama. Setiap nama diubah ke huruf kecil lalu diperiksa apakah memuat kata kunci. Algoritma ini dipilih karena data tidak perlu terurut berdasarkan nama dan jumlahnya kecil, serta memungkinkan pencarian sebagian nama (misalnya "fisika"). Binary search tidak dipakai karena mengharuskan data terurut berdasarkan nama, padahal data diurutkan berdasarkan prioritas.

## 7. Pengujian

Program diuji dengan 10 kasus (rincian di `docs/pengujian.md`) mencakup alur normal, belum ada data, pencarian ditemukan dan tidak ditemukan, pengurutan, menu salah, nilai di luar rentang, tambah mata kuliah, total bobot salah, dan kapasitas penuh. Seluruhnya berhasil. Satu kelemahan kecil: input menu `2.5` dibulatkan menjadi menu 2.

## 8. Batasan dan pengembangan

Data hilang setelah program ditutup karena belum ada penyimpanan file. Pengembangan berikutnya dapat berupa penyimpanan ke file, fitur edit dan hapus mata kuliah, serta perhitungan IP semester berdasarkan sks.
