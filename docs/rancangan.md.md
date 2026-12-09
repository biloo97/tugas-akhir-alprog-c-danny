# Rancangan: Pelacak Nilai "UAS Minimal Berapa Biar Aku Dapat A?"

## 1. Rancangan data

```
KONSTANTA
    MAKS_MATKUL    = 20
    MAKS_KOMPONEN  = 10

STRUCT Komponen
    nama    : string
    bobot   : real      // persen, 0 < bobot <= 100
    nilai   : real      // 0..100, hanya bermakna bila terisi = 1
    terisi  : integer   // 1 = nilai sudah keluar, 0 = belum

STRUCT Matkul
    nama            : string
    sks             : integer
    target          : real      // nilai minimal yang ingin dicapai (batas A, diisi pengguna)
    jumlahKomponen  : integer
    komponen        : array[MAKS_KOMPONEN] of Komponen
    nilaiSementara  : real      // kontribusi komponen yang sudah terisi
    perluRataRata   : real      // nilai minimal untuk komponen yang belum keluar (UAS minimal)
    status          : integer   // 0 = bisa dicapai, 1 = tidak mungkin, 2 = semua nilai sudah lengkap

VARIABEL GLOBAL (di main)
    daftar  : array[MAKS_MATKUL] of Matkul
    jumlah  : integer = 0
```

## 2. Daftar fungsi dan tanggung jawab

| Fungsi | Tanggung jawab |
|---|---|
| `bacaAngka(pesan, min, maks)` | Membaca bilangan dengan validasi rentang dan input bukan angka |
| `bacaTeks(pesan)` | Membaca teks, menolak input kosong |
| `tambahMatkul` | Menambah satu mata kuliah beserta komponen dan bobotnya (total bobot harus 100) |
| `isiNilai` | Mengisi atau mengubah nilai satu komponen pada mata kuliah terpilih |
| `hitungUasMinimal` | Menghitung nilai sementara, nilai minimal sisa komponen, dan status mata kuliah |
| `tampilData` | Menampilkan semua mata kuliah beserta nilai sementara dan UAS minimal |
| `urutkanMatkul` | Mengurutkan mata kuliah dari UAS minimal terbesar (insertion sort) |
| `cariMatkul` | Mencari mata kuliah berdasarkan nama (sequential search) |
| `muatDataContoh` | Mengisi 6 data contoh untuk demonstrasi |

## 3. Pseudocode

### 3.1 Program utama

```
ALGORITMA main
    jumlah <- 0
    muatDataContoh(daftar, jumlah)
    ulangi
        tampilkan menu:
            1. Tambah mata kuliah
            2. Isi/ubah nilai komponen
            3. Tampilkan data dan UAS minimal
            4. Urutkan berdasarkan prioritas (UAS minimal terbesar)
            5. Cari mata kuliah
            0. Keluar
        pilihan <- bacaAngka("Pilih menu", 0, 5)
        pilih pilihan
            1 : tambahMatkul(daftar, jumlah)
            2 : isiNilai(daftar, jumlah)
            3 : tampilData(daftar, jumlah)
            4 : urutkanMatkul(daftar, jumlah)
            5 : cariMatkul(daftar, jumlah)
            0 : tampilkan "Sampai jumpa"
    sampai pilihan = 0
```

### 3.2 Validasi masukan

```
FUNGSI bacaAngka(pesan, min, maks) -> real
    ulangi
        tampilkan pesan
        baca masukan
        jika masukan bukan angka
            tampilkan "Masukan harus berupa angka"; bersihkan sisa input
        jika tidak, jika angka < min ATAU angka > maks
            tampilkan "Nilai harus antara min dan maks"
        jika tidak
            kembalikan angka
    sampai valid

FUNGSI bacaTeks(pesan) -> string
    ulangi
        tampilkan pesan; baca satu baris; buang spasi di ujung
        jika teks kosong
            tampilkan "Tidak boleh kosong"
    sampai teks tidak kosong
    kembalikan teks
```

### 3.3 Tambah mata kuliah

```
PROSEDUR tambahMatkul(daftar, jumlah)
    jika jumlah = MAKS_MATKUL
        tampilkan "Kapasitas penuh"; selesai

    m.nama   <- bacaTeks("Nama mata kuliah")
    m.sks    <- bacaAngka("SKS", 1, 6)
    m.target <- bacaAngka("Nilai target (batas nilai A mata kuliah ini)", 0, 100)
    n        <- bacaAngka("Jumlah komponen", 1, MAKS_KOMPONEN)

    ulangi                                  // ulangi bila total bobot salah
        total <- 0
        untuk i <- 0 sampai n-1
            m.komponen[i].nama   <- bacaTeks("Nama komponen ke-i")
            m.komponen[i].bobot  <- bacaAngka("Bobot (%)", 1, 100)
            m.komponen[i].terisi <- 0
            m.komponen[i].nilai  <- 0
            total <- total + m.komponen[i].bobot
        jika total tidak sama dengan 100
            tampilkan "Total bobot harus 100%, sekarang total persen. Ulangi."
    sampai total = 100

    m.jumlahKomponen <- n
    hitungUasMinimal(m)
    daftar[jumlah] <- m
    jumlah <- jumlah + 1
    tampilkan "Mata kuliah ditambahkan"
```

### 3.4 Isi nilai

```
PROSEDUR isiNilai(daftar, jumlah)
    jika jumlah = 0
        tampilkan "Belum ada data. Tambahkan mata kuliah dulu"; selesai

    daftar semua mata kuliah dengan nomor urut
    pm <- bacaAngka("Pilih nomor mata kuliah", 1, jumlah) - 1

    tampilkan komponen daftar[pm] dengan nomor, bobot, dan status terisi/belum
    pk <- bacaAngka("Pilih nomor komponen", 1, daftar[pm].jumlahKomponen) - 1
    nilai <- bacaAngka("Nilai (0-100)", 0, 100)

    daftar[pm].komponen[pk].nilai  <- nilai
    daftar[pm].komponen[pk].terisi <- 1
    hitungUasMinimal(daftar[pm])
    tampilkan "Nilai tersimpan"
```

### 3.5 Hitung UAS minimal (pengolahan data)

```
PROSEDUR hitungUasMinimal(m)               // m dikirim lewat pointer
    akumulasi <- 0                         // kontribusi komponen yang sudah terisi
    bobotSisa <- 0                         // total bobot komponen yang belum terisi

    untuk i <- 0 sampai m.jumlahKomponen-1
        jika m.komponen[i].terisi = 1
            akumulasi <- akumulasi + m.komponen[i].bobot * m.komponen[i].nilai / 100
        jika tidak
            bobotSisa <- bobotSisa + m.komponen[i].bobot

    m.nilaiSementara <- akumulasi

    jika bobotSisa = 0
        m.perluRataRata <- -1
        m.status <- 2                      // semua nilai sudah lengkap
    jika tidak
        perlu <- (m.target - akumulasi) * 100 / bobotSisa
        jika perlu < 0
            perlu <- 0                     // target sudah pasti tercapai
        m.perluRataRata <- perlu
        jika perlu > 100
            m.status <- 1                  // target tidak mungkin tercapai
        jika tidak
            m.status <- 0
```

Catatan: bila hanya UAS yang belum terisi, `perluRataRata` sama dengan UAS minimal.

### 3.6 Tampilkan data

```
PROSEDUR tampilData(daftar, jumlah)
    jika jumlah = 0
        tampilkan "Belum ada data"; selesai

    cetak judul tabel
    untuk i <- 0 sampai jumlah-1
        cetak nomor, nama, sks, target, nilaiSementara
        pilih daftar[i].status
            0 : cetak "UAS minimal: " perluRataRata
            1 : cetak "Target tidak mungkin tercapai (butuh > 100)"
            2 : cetak "Semua nilai sudah lengkap. Nilai akhir: " nilaiSementara
```

### 3.7 Sorting: insertion sort (menurun menurut UAS minimal)

Kunci urut: `perluRataRata`. Mata kuliah berstatus "tidak mungkin" (nilai > 100) otomatis berada di awal, dan yang sudah lengkap (-1) berada di akhir.

```
PROSEDUR urutkanMatkul(daftar, jumlah)
    jika jumlah = 0
        tampilkan "Belum ada data"; selesai

    untuk i <- 1 sampai jumlah-1
        kunci <- daftar[i]
        j <- i - 1
        selama j >= 0 DAN daftar[j].perluRataRata < kunci.perluRataRata
            daftar[j+1] <- daftar[j]
            j <- j - 1
        daftar[j+1] <- kunci

    tampilkan "Diurutkan berdasarkan prioritas"
    tampilData(daftar, jumlah)
```

Alasan memilih insertion sort: data kecil (maks. 20), mudah dijelaskan, stabil, dan cepat bila data sudah hampir terurut (misalnya setelah satu nilai diubah).

### 3.8 Searching: sequential search

```
PROSEDUR cariMatkul(daftar, jumlah)
    jika jumlah = 0
        tampilkan "Belum ada data"; selesai

    kunci <- kecilkanHuruf(bacaTeks("Nama mata kuliah yang dicari"))
    ditemukan <- 0
    untuk i <- 0 sampai jumlah-1
        jika kunci adalah bagian dari kecilkanHuruf(daftar[i].nama)
            cetak detail daftar[i] (nama, sks, target, nilaiSementara, UAS minimal)
            ditemukan <- ditemukan + 1
    jika ditemukan = 0
        tampilkan "Mata kuliah tidak ditemukan"
```

Alasan memilih sequential search: data tidak perlu terurut dan jumlahnya kecil, serta mendukung pencarian sebagian nama.

### 3.9 Data contoh

```
PROSEDUR muatDataContoh(daftar, jumlah)
    isi 6 mata kuliah contoh (mata kuliah semester ini, nilai simulasi, bobot Tugas/Kuis/UTS/UAS berbeda-beda,
    sebagian nilai sudah terisi, UAS belum terisi), target 80
    jumlah <- 6
    // satu data sengaja dibuat target tidak mungkin tercapai,
    // satu data sengaja dibuat semua nilai sudah lengkap
```


## 4. Kode non final (tahap 2)

Kode berikut versi awal yang sudah bisa dikompilasi dan dijalankan. Struct dan fungsinya mengikuti rancangan di atas, termasuk nama `hitungUasMinimal`, `muatDataContoh`, dan `perluRataRata`.

Yang sudah ada: struct `Komponen` dan `Matkul`, validasi masukan (`bacaAngka`, `bacaTeks`), tambah mata kuliah dengan pemeriksaan total bobot 100%, isi atau ubah nilai komponen, perhitungan nilai sementara dan UAS minimal, tampil data, serta 2 data contoh.

Yang belum ada: sorting (insertion sort), searching (sequential search), 4 data contoh lainnya, dan pengujian menyeluruh. Fitur-fitur itu dikerjakan di tahap 3.

Cara menjalankan:

```
gcc src/main.c -o pelacak
./pelacak
```

Uji singkat pada versi ini: menu 3 menampilkan Algoritma dan Pemrograman (sementara 52.50, UAS minimal 68.8) dan Rangkaian Listrik (sementara 38.00, tidak mungkin, butuh 140.0). Pilihan menu `9` dan `abc` ditolak. Nilai `150` ditolak, lalu `88` diterima dan Rangkaian Listrik menjadi 64.40. Total bobot 90% ditolak dan diminta mengulang.

```c
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAKS_MATKUL 20
#define MAKS_KOMPONEN 10

struct Komponen {
    char nama[30];
    float bobot;
    float nilai;
    int terisi;
};

struct Matkul {
    char nama[50];
    int sks;
    float target;
    int jumlahKomponen;
    struct Komponen komponen[MAKS_KOMPONEN];
    float nilaiSementara;
    float perluRataRata;
    int status;
};

float bacaAngka(char pesan[], float min, float maks) {
    char baris[100];
    float x;
    while (1) {
        printf("%s", pesan);
        if (fgets(baris, sizeof(baris), stdin) == NULL) {
            exit(0);
        }
        if (sscanf(baris, "%f", &x) != 1) {
            printf("Masukan harus berupa angka!\n");
        } else if (x < min || x > maks) {
            printf("Nilai harus antara %.0f dan %.0f!\n", min, maks);
        } else {
            return x;
        }
    }
}

void bacaTeks(char pesan[], char hasil[], int ukuran) {
    while (1) {
        printf("%s", pesan);
        if (fgets(hasil, ukuran, stdin) == NULL) {
            exit(0);
        }
        hasil[strcspn(hasil, "\n")] = '\0';
        if (strlen(hasil) > 0) {
            return;
        }
        printf("Tidak boleh kosong!\n");
    }
}

void hitungUasMinimal(struct Matkul *m) {
    float akumulasi = 0, bobotSisa = 0;
    int i;

    for (i = 0; i < m->jumlahKomponen; i++) {
        if (m->komponen[i].terisi == 1) {
            akumulasi += m->komponen[i].bobot * m->komponen[i].nilai / 100;
        } else {
            bobotSisa += m->komponen[i].bobot;
        }
    }
    m->nilaiSementara = akumulasi;

    if (bobotSisa == 0) {
        m->perluRataRata = -1;
        m->status = 2;
    } else {
        m->perluRataRata = (m->target - akumulasi) * 100 / bobotSisa;
        if (m->perluRataRata < 0) {
            m->perluRataRata = 0;
        }
        if (m->perluRataRata > 100) {
            m->status = 1;
        } else {
            m->status = 0;
        }
    }
}

void tambahMatkul(struct Matkul daftar[], int *jumlah) {
    struct Matkul m;
    float total;
    int i;

    if (*jumlah >= MAKS_MATKUL) {
        printf("Kapasitas penuh.\n");
        return;
    }

    bacaTeks("Nama mata kuliah: ", m.nama, sizeof(m.nama));
    m.sks = (int)bacaAngka("SKS (1-6): ", 1, 6);
    m.target = bacaAngka("Nilai target (0-100): ", 0, 100);
    m.jumlahKomponen = (int)bacaAngka("Jumlah komponen: ", 1, (float)MAKS_KOMPONEN);

    do {
        total = 0;
        for (i = 0; i < m.jumlahKomponen; i++) {
            printf("Komponen ke-%d\n", i + 1);
            bacaTeks("  Nama: ", m.komponen[i].nama, sizeof(m.komponen[i].nama));
            m.komponen[i].bobot = bacaAngka("  Bobot (%): ", 1, 100);
            m.komponen[i].nilai = 0;
            m.komponen[i].terisi = 0;
            total += m.komponen[i].bobot;
        }
        if (total < 99.99 || total > 100.01) {
            printf("Total bobot harus 100%%, sekarang %.1f%%. Ulangi.\n", total);
        }
    } while (total < 99.99 || total > 100.01);

    hitungUasMinimal(&m);
    daftar[*jumlah] = m;
    (*jumlah)++;
    printf("Mata kuliah ditambahkan.\n");
}

void isiNilai(struct Matkul daftar[], int jumlah) {
    int i, pm, pk;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        printf("%d. %s\n", i + 1, daftar[i].nama);
    }
    pm = (int)bacaAngka("Pilih nomor mata kuliah: ", 1, (float)jumlah) - 1;

    for (i = 0; i < daftar[pm].jumlahKomponen; i++) {
        printf("%d. %s (%.0f%%)\n", i + 1, daftar[pm].komponen[i].nama, daftar[pm].komponen[i].bobot);
    }
    pk = (int)bacaAngka("Pilih nomor komponen: ", 1, (float)daftar[pm].jumlahKomponen) - 1;
    daftar[pm].komponen[pk].nilai = bacaAngka("Nilai (0-100): ", 0, 100);
    daftar[pm].komponen[pk].terisi = 1;
    hitungUasMinimal(&daftar[pm]);
    printf("Nilai tersimpan.\n");
}

void tampilData(struct Matkul daftar[], int jumlah) {
    int i;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-28s %-7s %-9s %s\n", "No", "Mata kuliah", "Target", "Sementara", "Yang dibutuhkan");
    for (i = 0; i < jumlah; i++) {
        printf("%-3d %-28s %-7.1f %-9.2f ", i + 1, daftar[i].nama, daftar[i].target, daftar[i].nilaiSementara);
        if (daftar[i].status == 0) {
            printf("UAS minimal %.1f\n", daftar[i].perluRataRata);
        } else if (daftar[i].status == 1) {
            printf("Tidak mungkin (butuh %.1f)\n", daftar[i].perluRataRata);
        } else {
            printf("Nilai sudah lengkap\n");
        }
    }
}

void muatDataContoh(struct Matkul daftar[], int *jumlah) {
    strcpy(daftar[0].nama, "Algoritma dan Pemrograman");
    daftar[0].sks = 4;
    daftar[0].target = 80;
    daftar[0].jumlahKomponen = 3;
    strcpy(daftar[0].komponen[0].nama, "Tugas");
    daftar[0].komponen[0].bobot = 30;
    daftar[0].komponen[0].nilai = 90;
    daftar[0].komponen[0].terisi = 1;
    strcpy(daftar[0].komponen[1].nama, "UTS");
    daftar[0].komponen[1].bobot = 30;
    daftar[0].komponen[1].nilai = 85;
    daftar[0].komponen[1].terisi = 1;
    strcpy(daftar[0].komponen[2].nama, "UAS");
    daftar[0].komponen[2].bobot = 40;
    daftar[0].komponen[2].nilai = 0;
    daftar[0].komponen[2].terisi = 0;

    strcpy(daftar[1].nama, "Rangkaian Listrik");
    daftar[1].sks = 4;
    daftar[1].target = 80;
    daftar[1].jumlahKomponen = 4;
    strcpy(daftar[1].komponen[0].nama, "Tugas");
    daftar[1].komponen[0].bobot = 20;
    daftar[1].komponen[0].nilai = 60;
    daftar[1].komponen[0].terisi = 1;
    strcpy(daftar[1].komponen[1].nama, "Kuis");
    daftar[1].komponen[1].bobot = 20;
    daftar[1].komponen[1].nilai = 55;
    daftar[1].komponen[1].terisi = 1;
    strcpy(daftar[1].komponen[2].nama, "UTS");
    daftar[1].komponen[2].bobot = 30;
    daftar[1].komponen[2].nilai = 50;
    daftar[1].komponen[2].terisi = 1;
    strcpy(daftar[1].komponen[3].nama, "UAS");
    daftar[1].komponen[3].bobot = 30;
    daftar[1].komponen[3].nilai = 0;
    daftar[1].komponen[3].terisi = 0;

    *jumlah = 2;
    hitungUasMinimal(&daftar[0]);
    hitungUasMinimal(&daftar[1]);
}

int main(void) {
    struct Matkul daftar[MAKS_MATKUL];
    int jumlah = 0;
    int pilihan;

    muatDataContoh(daftar, &jumlah);

    do {
        printf("\nMENU\n");
        printf("1. Tambah mata kuliah\n");
        printf("2. Isi / ubah nilai komponen\n");
        printf("3. Tampilkan data\n");
        printf("0. Keluar\n");
        pilihan = (int)bacaAngka("Pilih menu: ", 0, 3);

        switch (pilihan) {
            case 1: tambahMatkul(daftar, &jumlah); break;
            case 2: isiNilai(daftar, jumlah); break;
            case 3: tampilData(daftar, jumlah); break;
            case 0: printf("Sampai jumpa.\n"); break;
        }
    } while (pilihan != 0);

    return 0;
}
```
