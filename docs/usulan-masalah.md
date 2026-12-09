# Usulan Masalah: Pelacak Nilai "UAS Minimal Berapa Biar Aku Dapat A?"

Nama / Kelas: Danny Magalih Abielo Wudd / MKB 1A

## 1. Konteks dan pengguna
Masalah dialami mahasiswa UPI Kampus Purwakarta, terutama saat pertengahan hingga akhir semester ketika sebagian nilai komponen (tugas, kuis, UTS) sudah keluar tetapi UAS belum dilaksanakan.

## 2. Masalah dan cara saat ini
Setiap mata kuliah punya bobot komponen yang berbeda-beda (misalnya tugas, kuis, UTS, UAS dengan persentase masing-masing), sehingga mahasiswa sulit memperkirakan posisi nilainya. Saat ini mahasiswa menghitung manual di kalkulator atau catatan HP, dan hitungannya harus diulang setiap ada nilai baru. Akibatnya mahasiswa sering tidak tahu mata kuliah mana yang perlu diprioritaskan untuk belajar menjelang UAS.

## 3. Bukti tahap Empathize
Ringkasan wawancara singkat dengan "Mahasiswa A", mahasiswa MKB angkatan 2026 (identitas dianonimkan), pada 2 Desember 2026:

- Ia mengaku kesulitan menentukan mata kuliah mana yang harus dipelajari lebih dulu untuk persiapan UAS.
- Penyebabnya, ia bingung mata kuliah mana yang nilainya paling kurang, sehingga tidak tahu di mana usaha belajar paling dibutuhkan.
- Dari sini disimpulkan kebutuhan utamanya adalah informasi yang jelas tentang mata kuliah mana yang paling mendesak.

## 4. Solusi dan manfaat
Program terminal berbahasa C tempat pengguna memasukkan mata kuliah, bobot tiap komponen (dalam persen), dan nilai komponen yang sudah keluar. Program menghitung:
- nilai sementara tiap mata kuliah dari komponen yang sudah terisi, dan
- nilai UAS minimal yang dibutuhkan untuk mencapai nilai target (batas nilai A diisi pengguna sesuai ketentuan mata kuliahnya), atau pemberitahuan bahwa target tidak mungkin tercapai (UAS minimal > 100).

Manfaatnya, mahasiswa langsung tahu target UAS tiap mata kuliah dan mata kuliah mana yang paling mendesak.

## 5. Batasan
- Tidak menyimpan data ke file (opsional) dan tidak ada GUI atau internet.
- Tidak menyediakan aturan konversi nilai resmi; batas nilai target diinput pengguna.
- Bila lebih dari satu komponen belum terisi, program menghitung nilai rata-rata minimal untuk seluruh komponen yang tersisa (sama dengan UAS minimal bila hanya UAS yang belum keluar).

## 6. Rencana data, sorting, dan searching
Data. Array of struct `Matkul` (kapasitas 20 mata kuliah): nama, sks, target nilai, dan array komponen (nama, bobot, nilai, status sudah terisi atau belum). Disiapkan 6 data contoh (mata kuliah semester ini dengan nilai simulasi) untuk demonstrasi.

Sorting. Mengurutkan mata kuliah berdasarkan UAS minimal dari yang terbesar (prioritas belajar), dengan algoritma buatan sendiri (rencana: insertion sort atau selection sort) dan alasan pemilihan dijelaskan di laporan.

Searching. Mencari mata kuliah berdasarkan nama (tidak peka huruf besar/kecil) dengan sequential search buatan sendiri, karena data kecil dan tidak harus terurut.

Rencana fungsi (minimal 4 di luar `main`). `tambahMatkul`, `isiNilai`, `hitungUasMinimal`, `urutkanMatkul`, `cariMatkul`, `tampilData`.
