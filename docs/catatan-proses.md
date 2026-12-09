# Catatan Proses

Nama / Kelas: Danny Magalih Abielo Wudd / MKB 1A

## Entri 1: Tahap 1, Usulan masalah (2 Desember 2026)

Pekerjaan. Pada 2 Desember saya mewawancarai seorang mahasiswa MKB angkatan 2026. Ia kesulitan menentukan mata kuliah mana yang harus dipelajari lebih dulu untuk UAS karena bingung mata kuliah mana yang nilainya paling kurang. Dari situ saya memilih ide pelacak nilai komponen per mata kuliah dan menyusun `docs/usulan-masalah.md` pada 3 Desember.

Kendala / keputusan. Awalnya saya ingin fitur yang menghitung "UAS minimal" saja. Saat menyusun usulan, saya sadar sering ada komponen lain (tugas atau kuis) yang nilainya belum keluar. Saya memutuskan program menghitung rata-rata minimal untuk semua komponen yang belum terisi, yang sama dengan UAS minimal bila hanya UAS yang belum keluar.

Perubahan. Bagian "Batasan" di usulan diperbarui sesuai keputusan tersebut. Penyimpanan file tidak dimasukkan agar proyek tetap realistis.

## Entri 2: Tahap 2, Rancangan dan progres (4 Desember 2026)

Pekerjaan. Menyusun `docs/rancangan.md` yang berisi rancangan struct (`Komponen` dan `Matkul`), daftar fungsi, dan pseudocode seluruh fitur. Rumus yang dipakai: `perlu = (target - nilaiSementara) * 100 / bobotSisa`.

Kendala / keputusan. Saya harus memilih algoritma sorting dan searching. Saya memilih insertion sort untuk mengurutkan dari nilai yang dibutuhkan terbesar, karena datanya kecil (maksimal 20) dan mudah dijelaskan. Saya memilih sequential search berdasarkan nama karena data tidak terurut berdasarkan nama, sehingga binary search tidak cocok.

Perubahan. Kasus khusus ditambahkan di rancangan: mata kuliah yang tidak mungkin dicapai (nilai dibutuhkan lebih dari 100) dan yang nilainya sudah lengkap diberi status sendiri.

## Entri 3: Tahap 3, Implementasi (6 Desember 2026)

Pekerjaan. Menulis `src/main.c` dari rancangan, termasuk 5 data contoh yang mencakup tiga kondisi: bisa dicapai, tidak mungkin, dan sudah lengkap.

Kendala / keputusan. Saya menginginkan kode yang sederhana dan tidak berlebihan, sehingga strukturnya dijaga tetap satu berkas dan komentar akhirnya dihapus. Saya juga menaikkan batas komponen per mata kuliah dari 6 menjadi 10 karena 6 dirasa kurang untuk mata kuliah dengan banyak komponen. Untuk menguji kondisi "belum ada data", saya menambahkan opsi kompilasi `-DTANPA_CONTOH`.

Perubahan. Sebelum dan sesudah:

```c
#define MAKS_KOMPONEN 6     /* sebelum */
#define MAKS_KOMPONEN 10    /* sesudah */
```

## Entri 4: Tahap 3, Pengujian (7 Desember 2026)

Pekerjaan. Menjalankan 10 kasus uji dan mencatat hasilnya di `docs/pengujian.md`.

Kendala / keputusan. Ditemukan bahwa input menu `2.5` diperlakukan sebagai menu 2 karena `bacaAngka` membaca desimal lalu dibulatkan ke bawah. Karena tidak menyebabkan error dan tidak mengubah hasil perhitungan, saya memutuskan mencatatnya sebagai keterbatasan.

Perubahan. Keterbatasan ditulis di bagian kegagalan `docs/pengujian.md` dan di README.
