# Pengujian

Lingkungan pengujian: gcc (compile dengan `gcc src/main.c -o pelacak`), dijalankan lewat terminal.
Untuk kasus 2 (belum ada data), program dikompilasi tanpa data contoh: `gcc -DTANPA_CONTOH src/main.c -o pelacak`.
Kasus 1 sampai 9 memakai 6 data contoh bawaan program (mata kuliah semester ini dengan nilai simulasi, target nilai semua 80).

| No. | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|---|---|---|---|---|---|
| 1 | Alur normal: pilih menu 3 (tampilkan data) | Keenam data contoh tampil lengkap dengan nilai sementara dan yang dibutuhkan | Pendidikan Pancasila: sementara 82.30, nilai sudah lengkap. Pendidikan Agama Islam: 62.40, UAS minimal 58.7. Algoritma dan Pemrograman: 52.50, UAS minimal 68.8. Rangkaian Listrik: 38.00, tidak mungkin (butuh 140.0). Elektronika: 46.50, UAS minimal 83.8. Matematika Teknik: 50.60, UAS minimal 98.0 | Berhasil | Cocok dengan hitungan manual |
| 2 | Belum ada data: jalankan versi tanpa data contoh, pilih menu 3, 2, 4, dan 5 | Setiap menu menampilkan pesan bahwa belum ada data, program tidak error | Keempat menu menampilkan "Belum ada data..." | Berhasil | |
| 3 | Pencarian ditemukan: menu 5, ketik `listrik` | Rangkaian Listrik tampil, walau huruf kecil dan hanya sebagian nama | Baris Rangkaian Listrik tampil | Berhasil | |
| 4 | Pencarian tidak ditemukan: menu 5, ketik `xyz` | Muncul pesan tidak ditemukan | "Mata kuliah tidak ditemukan." | Berhasil | |
| 5 | Pengurutan dari urutan awal yang belum teratur: menu 4 | Urut dari yang paling mendesak: Rangkaian Listrik (140.0), Matematika Teknik (98.0), Elektronika (83.8), Algoritma dan Pemrograman (68.8), Pendidikan Agama Islam (58.7), Pendidikan Pancasila (sudah lengkap) paling bawah | Urutan tampil sesuai harapan | Berhasil | |
| 6 | Pilihan menu salah: ketik `9`, lalu `abc` | Ditolak dan diminta mengulang | `9` menghasilkan "Nilai harus antara 0 dan 5!", `abc` menghasilkan "Masukan harus berupa angka!" | Berhasil | |
| 7 | Isi nilai di luar rentang lalu valid: menu 2, pilih Rangkaian Listrik (nomor 4), komponen UAS (nomor 4), nilai `150`, lalu `88` | `150` ditolak. Setelah `88`, nilai sementara menjadi 38 + 30 × 88/100 = 64.40 dan status menjadi lengkap | `150` ditolak ("Nilai harus antara 0 dan 100!"). Setelah `88`, Rangkaian Listrik menjadi 64.40 dan "Nilai sudah lengkap" | Berhasil | |
| 8 | Tambah mata kuliah valid: nama Uji, 2 SKS, target 80, komponen Tugas 50% dan UAS 50%, lalu isi Tugas = 90 | Sementara 45.00; UAS minimal = (80 − 45) × 100/50 = 70.0 | Uji (nomor 7) tampil dengan sementara 45.00 dan UAS minimal 70.0 | Berhasil | |
| 9 | Total bobot salah: komponen Tugas 50% dan UAS 40% (total 90%) | Ditolak dan diminta memasukkan ulang semua komponen | Muncul "Total bobot harus 100%, sekarang 90.0%. Masukkan ulang." lalu diminta mengulang. Setelah diisi 50% dan 50%, data diterima | Berhasil | |
| 10 | Kapasitas penuh: tambah 14 mata kuliah (6 + 14 = 20), lalu coba tambah yang ke-21 | Data ke-21 ditolak | 14 data berhasil ditambahkan, percobaan berikutnya menampilkan "Kapasitas penuh (maksimal 20 mata kuliah)." | Berhasil | |

## Catatan kegagalan dan keterbatasan

Seluruh 10 kasus berhasil sesuai harapan. Satu hal kecil yang ditemukan: pilihan menu dibaca sebagai bilangan desimal lalu dibulatkan ke bawah, sehingga input `2.5` diperlakukan sebagai menu 2. Dugaan penyebabnya adalah fungsi `bacaAngka` dipakai bersama untuk angka desimal dan pilihan menu. Hal ini tidak membuat program error sehingga dibiarkan.
