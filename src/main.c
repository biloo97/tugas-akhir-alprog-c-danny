#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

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
    float perlu;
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

void kecilkan(char dari[], char ke[]) {
    int i;
    for (i = 0; dari[i] != '\0'; i++) {
        ke[i] = tolower((unsigned char)dari[i]);
    }
    ke[i] = '\0';
}

void hitung(struct Matkul *m) {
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
        m->perlu = -1;
        m->status = 2;
    } else {
        m->perlu = (m->target - akumulasi) * 100 / bobotSisa;
        if (m->perlu < 0) {
            m->perlu = 0;
        }
        if (m->perlu > 100) {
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
        printf("Kapasitas penuh (maksimal %d mata kuliah).\n", MAKS_MATKUL);
        return;
    }

    bacaTeks("Nama mata kuliah: ", m.nama, sizeof(m.nama));
    m.sks = (int)bacaAngka("SKS (1-6): ", 1, 6);
    m.target = bacaAngka("Nilai target / batas nilai A (0-100): ", 0, 100);
    m.jumlahKomponen = (int)bacaAngka("Jumlah komponen nilai: ", 1, MAKS_KOMPONEN);

    do {
        total = 0;
        for (i = 0; i < m.jumlahKomponen; i++) {
            printf("Komponen ke-%d\n", i + 1);
            bacaTeks("  Nama (contoh: Tugas, UTS, UAS): ", m.komponen[i].nama, sizeof(m.komponen[i].nama));
            m.komponen[i].bobot = bacaAngka("  Bobot (%): ", 1, 100);
            m.komponen[i].nilai = 0;
            m.komponen[i].terisi = 0;
            total += m.komponen[i].bobot;
        }
        if (total < 99.99 || total > 100.01) {
            printf("Total bobot harus 100%%, sekarang %.1f%%. Masukkan ulang.\n", total);
        }
    } while (total < 99.99 || total > 100.01);

    hitung(&m);
    daftar[*jumlah] = m;
    (*jumlah)++;
    printf("Mata kuliah berhasil ditambahkan.\n");
}

void isiNilai(struct Matkul daftar[], int jumlah) {
    int i, pm, pk;
    float nilai;

    if (jumlah == 0) {
        printf("Belum ada data. Tambahkan mata kuliah dulu.\n");
        return;
    }

    for (i = 0; i < jumlah; i++) {
        printf("%d. %s\n", i + 1, daftar[i].nama);
    }
    pm = (int)bacaAngka("Pilih nomor mata kuliah: ", 1,     jumlah) - 1;

    for (i = 0; i < daftar[pm].jumlahKomponen; i++) {
        printf("%d. %s (%.0f%%) - ", i + 1, daftar[pm].komponen[i].nama, daftar[pm].komponen[i].bobot);
        if (daftar[pm].komponen[i].terisi) {
            printf("nilai %.1f\n", daftar[pm].komponen[i].nilai);
        } else {
            printf("belum diisi\n");
        }
    }
    pk = (int)bacaAngka("Pilih nomor komponen: ", 1, daftar[pm].jumlahKomponen) - 1;
    nilai = bacaAngka("Nilai (0-100): ", 0, 100);

    daftar[pm].komponen[pk].nilai = nilai;
    daftar[pm].komponen[pk].terisi = 1;
    hitung(&daftar[pm]);
    printf("Nilai tersimpan.\n");
}

void cetakBaris(struct Matkul m, int no) {
    printf("%-3d %-30s %-4d %-7.1f %-9.2f ", no, m.nama, m.sks, m.target, m.nilaiSementara);
    if (m.status == 0) {
        printf("UAS minimal %.1f\n", m.perlu);
    } else if (m.status == 1) {
        printf("Tidak mungkin (butuh %.1f)\n", m.perlu);
    } else {
        printf("Nilai sudah lengkap\n");
    }
}

void tampilData(struct Matkul daftar[], int jumlah) {
    int i;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    printf("\n%-3s %-30s %-4s %-7s %-9s %s\n", "No", "Mata kuliah", "SKS", "Target", "Sementara", "Yang dibutuhkan");
    for (i = 0; i < jumlah; i++) {
        cetakBaris(daftar[i], i + 1);
    }
}

void urutkanMatkul(struct Matkul daftar[], int jumlah) {
    int i, j;
    struct Matkul kunci;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    for (i = 1; i < jumlah; i++) {
        kunci = daftar[i];
        j = i - 1;
        while (j >= 0 && daftar[j].perlu < kunci.perlu) {
            daftar[j + 1] = daftar[j];
            j--;
        }
        daftar[j + 1] = kunci;
    }
    printf("Data diurutkan dari yang paling mendesak.\n");
    tampilData(daftar, jumlah);
}

void cariMatkul(struct Matkul daftar[], int jumlah) {
    char kunci[50], kunciKecil[50], namaKecil[50];
    int i, ketemu = 0;

    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    bacaTeks("Nama mata kuliah yang dicari: ", kunci, sizeof(kunci));
    kecilkan(kunci, kunciKecil);

    for (i = 0; i < jumlah; i++) {
        kecilkan(daftar[i].nama, namaKecil);
        if (strstr(namaKecil, kunciKecil) != NULL) {
            if (ketemu == 0) {
                printf("\n%-3s %-30s %-4s %-7s %-9s %s\n", "No", "Mata kuliah", "SKS", "Target", "Sementara", "Yang dibutuhkan");
            }
            cetakBaris(daftar[i], i + 1);
            ketemu++;
        }
    }
    if (ketemu == 0) {
        printf("Mata kuliah tidak ditemukan.\n");
    }
}

void setKomponen(struct Matkul *m, int i, char nama[], float bobot, float nilai, int terisi) {
    strcpy(m->komponen[i].nama, nama);
    m->komponen[i].bobot = bobot;
    m->komponen[i].nilai = nilai;
    m->komponen[i].terisi = terisi;
}

void setMatkul(struct Matkul *m, char nama[], int sks, float target, int jmlKomponen) {
    strcpy(m->nama, nama);
    m->sks = sks;
    m->target = target;
    m->jumlahKomponen = jmlKomponen;
}

void dataContoh(struct Matkul daftar[], int *jumlah) {
    setMatkul(&daftar[0], "Pendidikan Pancasila", 2, 80, 3);
    setKomponen(&daftar[0], 0, "Tugas", 30, 85, 1);
    setKomponen(&daftar[0], 1, "UTS", 30, 80, 1);
    setKomponen(&daftar[0], 2, "UAS", 40, 82, 1);

    setMatkul(&daftar[1], "Pendidikan Agama Islam", 2, 80, 3);
    setKomponen(&daftar[1], 0, "Tugas", 40, 90, 1);
    setKomponen(&daftar[1], 1, "UTS", 30, 88, 1);
    setKomponen(&daftar[1], 2, "UAS", 30, 0, 0);

    setMatkul(&daftar[2], "Algoritma dan Pemrograman", 4, 80, 3);
    setKomponen(&daftar[2], 0, "Tugas", 30, 90, 1);
    setKomponen(&daftar[2], 1, "UTS", 30, 85, 1);
    setKomponen(&daftar[2], 2, "UAS", 40, 0, 0);

    setMatkul(&daftar[3], "Rangkaian Listrik", 4, 80, 4);
    setKomponen(&daftar[3], 0, "Tugas", 20, 60, 1);
    setKomponen(&daftar[3], 1, "Kuis", 20, 55, 1);
    setKomponen(&daftar[3], 2, "UTS", 30, 50, 1);
    setKomponen(&daftar[3], 3, "UAS", 30, 0, 0);

    setMatkul(&daftar[4], "Elektronika", 4, 80, 4);
    setKomponen(&daftar[4], 0, "Tugas", 20, 85, 1);
    setKomponen(&daftar[4], 1, "Kuis", 10, 70, 1);
    setKomponen(&daftar[4], 2, "UTS", 30, 75, 1);
    setKomponen(&daftar[4], 3, "UAS", 40, 0, 0);

    setMatkul(&daftar[5], "Matematika Teknik", 4, 80, 4);
    setKomponen(&daftar[5], 0, "Tugas", 20, 75, 1);
    setKomponen(&daftar[5], 1, "Kuis", 20, 70, 1);
    setKomponen(&daftar[5], 2, "UTS", 30, 72, 1);
    setKomponen(&daftar[5], 3, "UAS", 30, 0, 0);

    *jumlah = 6;
    for (int i = 0; i < *jumlah; i++) {
        hitung(&daftar[i]);
    }
}

int main(void) {
    struct Matkul daftar[MAKS_MATKUL];
    int jumlah = 0;
    int pilihan;

#ifndef TANPA_CONTOH
    dataContoh(daftar, &jumlah);
#endif
    printf("=== Pelacak Nilai: UAS Minimal Berapa Biar Aku Dapat A? ===\n");
    if (jumlah > 0) {
        printf("(sudah ada %d data contoh)\n", jumlah);
    }

    do {
        printf("\nMENU\n");
        printf("1. Tambah mata kuliah\n");
        printf("2. Isi / ubah nilai komponen\n");
        printf("3. Tampilkan data\n");
        printf("4. Urutkan berdasarkan prioritas\n");
        printf("5. Cari mata kuliah\n");
        printf("0. Keluar\n");
        pilihan = (int)bacaAngka("Pilih menu: ", 0, 5);

        switch (pilihan) {
            case 1: tambahMatkul(daftar, &jumlah); break;
            case 2: isiNilai(daftar, jumlah); break;
            case 3: tampilData(daftar, jumlah); break;
            case 4: urutkanMatkul(daftar, jumlah); break;
            case 5: cariMatkul(daftar, jumlah); break;
            case 0: printf("Semangat UAS-nya!\n"); break;
        }
    } while (pilihan != 0);

    return 0;
}
