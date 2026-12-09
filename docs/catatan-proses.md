# Catatan Proses

Nama / Kelas: Danny Magalih Abielo Wudd / MKB 1A

## Entri 1: Tahap 1, Observasi dan identifikasi masalah (30 November 2026)

Pekerjaan. Pada 30 November saya mulai mengamati kebiasaan belajar teman sekelas menjelang pekan UAS. Banyak yang panik dan bingung menentukan prioritas belajar karena komponen nilai selama satu semester (tugas, kuis, UTS, praktikum) tersebar dan belum dihitung secara jelas. Saya mencatat beberapa keluhan utama sebagai bahan untuk mencari topik proyek akhir.

Kendala / keputusan. Awalnya saya mempertimbangkan aplikasi jadwal belajar (to-do list). Saya menilai aplikasi seperti itu terlalu umum dan tidak menyentuh masalah utama mahasiswa, yaitu tidak tahu apakah posisi nilainya sudah aman. Saya memutuskan menggali masalah perhitungan bobot nilai ini lewat wawancara langsung.

Perubahan. Saya menyusun daftar pertanyaan singkat untuk wawancara dan membatasi fokus proyek pada pengelolaan nilai akademik mahasiswa MKB.

## Entri 2: Tahap 1, Wawancara dan usulan masalah (2–3 Desember 2026)

Pekerjaan. Pada 2 Desember saya mewawancarai seorang mahasiswa MKB angkatan 2026. Ia kesulitan menentukan mata kuliah mana yang harus dipelajari lebih dulu untuk UAS karena bingung mata kuliah mana yang nilainya paling kurang. Dari wawancara itu saya merumuskan ide pelacak nilai komponen per mata kuliah dan menyusun `docs/usulan-masalah.md` pada 3 Desember.

Kendala / keputusan. Awalnya saya hanya ingin fitur yang menghitung "UAS minimal". Saat menyusun usulan, saya sadar sering ada komponen lain (tugas besar atau kuis susulan) yang nilainya belum keluar bersamaan dengan UAS. Saya memutuskan program menghitung rata-rata minimal untuk semua komponen yang belum terisi, yang sama dengan UAS minimal bila hanya UAS yang belum keluar.

Perubahan. Bagian "Batasan" di `docs/usulan-masalah.md` diperbarui sesuai keputusan tersebut. Penyimpanan data ke file (.txt atau .csv) tidak dimasukkan agar cakupan proyek tetap realistis dan fokus pada struktur data di memori.

## Entri 3: Tahap 2, Rancangan struktur data dan algoritma (4 Desember 2026)

Pekerjaan. Menyusun `docs/rancangan.md` yang berisi rancangan struct (`Komponen` dan `Matkul`), alur menu, daftar fungsi, dan pseudocode seluruh fitur. Saya juga mengecek rumus `perlu = (target - nilaiSementara) * 100 / bobotSisa` dengan simulasi manual di kertas.

Kendala / keputusan. Saya harus memilih algoritma sorting dan searching. Untuk mengurutkan prioritas belajar dari nilai yang dibutuhkan terbesar, saya memilih insertion sort karena jumlah mata kuliah kecil (maksimal 20), sehingga kompleksitas O(n²) tidak berpengaruh, dan alurnya mudah dijelaskan. Untuk mencari mata kuliah berdasarkan nama, saya memilih sequential search karena data diurutkan menurut prioritas, bukan abjad, sehingga binary search tidak bisa dipakai tanpa mengacak urutan prioritas.

Perubahan. Saya menambahkan kasus khusus di rancangan: mata kuliah yang targetnya tidak mungkin dicapai (nilai dibutuhkan lebih dari 100) dan yang semua komponennya sudah terisi (bobot sisa 0) diberi status sendiri, supaya program tidak menampilkan angka negatif atau membagi dengan nol.

## Entri 4: Tahap 3, Implementasi dan penyesuaian kapasitas (5–6 Desember 2026)

Pekerjaan. Saya menerjemahkan rancangan ke bahasa C di `src/main.c` secara bertahap. Pada 5 Desember saya membangun kerangka menu, input data, dan fungsi perhitungan. Pada 6 Desember saya melengkapi sorting dan searching serta memasukkan 6 data contoh yang mencakup tiga kondisi: target bisa dicapai, tidak mungkin dicapai, dan nilai sudah lengkap.

Kendala / keputusan. Saya ingin kode yang sederhana dan mudah dikompilasi tanpa banyak header kustom, jadi strukturnya dijaga tetap dalam satu berkas (`src/main.c`). Saat mencoba memasukkan data mata kuliah praktikum, saya sadar batas 6 komponen per mata kuliah terlalu sempit karena ada mata kuliah dengan banyak kuis dan laporan mingguan. Untuk menguji kondisi "belum ada data" tanpa menghapus data contoh secara manual, saya menambahkan opsi kompilasi `-DTANPA_CONTOH`.

Perubahan. Saya menaikkan batas komponen per mata kuliah:

```c
#define MAKS_KOMPONEN 6     /* sebelum: terlalu sempit untuk mata kuliah praktikum */
#define MAKS_KOMPONEN 10    /* sesudah: cukup untuk kuis dan tugas mingguan */
```

## Entri 5: Tahap 3, Pengujian dan dokumentasi akhir (7–8 Desember 2026)

Pekerjaan. Pada 7 Desember saya menjalankan 10 kasus uji yang mencakup alur normal, belum ada data, pencarian ditemukan dan tidak ditemukan, pengurutan, menu salah, nilai di luar rentang, tambah mata kuliah, total bobot salah, dan kapasitas penuh, lalu mencatat hasilnya di `docs/pengujian.md`. Pada 8 Desember saya merapikan dokumentasi proyek dan menyusun README.

Kendala / keputusan. Saat menguji validasi masukan, saya menemukan bahwa input menu desimal seperti `2.5` dibaca sebagai menu 2, karena `bacaAngka` membaca desimal lalu dibulatkan ke bawah saat diubah ke `int`. Perilaku ini tidak menyebabkan crash, perulangan tanpa henti, atau kesalahan hitung, jadi saya memutuskan tidak mengubah fungsi pembacaan dan mencatatnya sebagai keterbatasan.

Perubahan. Keterbatasan ditulis di bagian "Catatan kegagalan dan keterbatasan" di `docs/pengujian.md` dan di bagian "Keterbatasan dan sumber" di README, bersama batasan bahwa data hilang saat program ditutup.
