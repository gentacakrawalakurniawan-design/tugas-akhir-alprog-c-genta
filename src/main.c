#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX      20
#define PANJANG  50
#define ID_AWAL  1001

/* Data disimpan dengan array paralel: indeks yang sama di semua array = satu laporan.
   status: 1 = hilang, 2 = ditemukan, 3 = sudah dikembalikan */
int  id[MAX]              = {1001, 1002, 1003, 1004, 1005};
char nama[MAX][PANJANG]   = {"Dompet Hitam", "Botol Minum", "Charger Laptop", "Payung Biru", "Flashdisk"};
char lokasi[MAX][PANJANG] = {"Perpustakaan", "Lab Komputer", "Ruang Kelas", "Kantin", "Laboratorium"};
char tanggal[MAX][11]     = {"01-12-2026", "01-12-2026", "30-11-2026", "29-11-2026", "01-12-2026"};
int  status[MAX]          = {1, 2, 1, 3, 2};
int  jumlah = 5;   /* ubah ke 0 untuk menguji kondisi belum ada data */

/* ================= INPUT ================= */

void buang_sisa_baris(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Membaca teks. Mengembalikan 0 jika kosong. */
int baca_teks(const char *pesan, char *tujuan, int ukuran) {
    printf("%s", pesan);
    tujuan[0] = '\0';
    fgets(tujuan, ukuran, stdin);
    if (strchr(tujuan, '\n') == NULL)
        buang_sisa_baris();
    tujuan[strcspn(tujuan, "\n")] = '\0';
    return strlen(tujuan) > 0;
}

/* Membaca bilangan bulat dalam rentang min..max */
int baca_angka(const char *pesan, int min, int max) {
    int x;
    while (1) {
        printf("%s", pesan);
        if (scanf("%d", &x) != 1) {
            if (feof(stdin)) {
                printf("\nInput berakhir. Program ditutup.\n");
                exit(0);
            }
            printf("  [!] Masukkan angka, bukan huruf.\n");
            buang_sisa_baris();
            continue;
        }
        buang_sisa_baris();
        if (x < min || x > max)
            printf("  [!] Nilai harus antara %d dan %d.\n", min, max);
        else
            return x;
    }
}

/* ================= TAMPILAN ================= */

char *nama_status(int s) {
    if (s == 1) return "Hilang";
    if (s == 2) return "Ditemukan";
    return "Sudah dikembalikan";
}

void cetak_header(void) {
    printf("%-6s %-20s %-16s %-11s %s\n", "ID", "Nama", "Lokasi", "Tanggal", "Status");
}

void cetak_baris(int i) {
    printf("%-6d %-20s %-16s %-11s %s\n",
           id[i], nama[i], lokasi[i], tanggal[i], nama_status(status[i]));
}

void tampilkan_menu(void) {
    printf("\n===== LOST AND FOUND UPI =====\n");
    printf("1. Laporkan barang\n");
    printf("2. Tampilkan semua laporan\n");
    printf("3. Cari barang berdasarkan ID\n");
    printf("4. Urutkan berdasarkan nama\n");
    printf("5. Rekap data\n");
    printf("6. Tandai sudah dikembalikan\n");
    printf("7. Keluar\n");
}

/* ================= FITUR ================= */

void tampilkan_semua(void) {
    int i;
    if (jumlah == 0) {
        printf("\nBelum ada laporan.\n");
        return;
    }
    printf("\n");
    cetak_header();
    for (i = 0; i < jumlah; i++)
        cetak_baris(i);
}

void tambah_laporan(void) {
    if (jumlah == MAX) {
        printf("\n[!] Data sudah penuh (maksimal %d laporan).\n", MAX);
        return;
    }

    printf("\n===== TAMBAH LAPORAN =====\n");
    while (!baca_teks("Nama barang : ", nama[jumlah], PANJANG))
        printf("  [!] Nama tidak boleh kosong.\n");
    while (!baca_teks("Lokasi      : ", lokasi[jumlah], PANJANG))
        printf("  [!] Lokasi tidak boleh kosong.\n");
    while (!baca_teks("Tanggal (DD-MM-YYYY): ", tanggal[jumlah], 11))
        printf("  [!] Tanggal tidak boleh kosong.\n");

    status[jumlah] = baca_angka("Jenis (1 = Hilang, 2 = Ditemukan): ", 1, 2);
    id[jumlah] = ID_AWAL + jumlah;
    jumlah++;

    printf("Laporan berhasil ditambahkan! ID: %d\n", id[jumlah - 1]);
}

/* Linear search berdasarkan ID. Mengembalikan indeks, atau -1 jika tidak ada. */
int cari_index(int cari) {
    int i;
    for (i = 0; i < jumlah; i++)
        if (id[i] == cari)
            return i;
    return -1;
}

void cari_laporan(void) {
    int idx;

    if (jumlah == 0) {
        printf("\nBelum ada data untuk dicari.\n");
        return;
    }

    idx = cari_index(baca_angka("\nMasukkan ID barang: ", ID_AWAL, ID_AWAL + MAX - 1));
    if (idx == -1) {
        printf("\nBarang dengan ID tersebut tidak ditemukan.\n");
        return;
    }

    printf("\nNama    : %s\n", nama[idx]);
    printf("Lokasi  : %s\n", lokasi[idx]);
    printf("Tanggal : %s\n", tanggal[idx]);
    printf("Status  : %s\n", nama_status(status[idx]));
}

/* Selection sort berdasarkan nama (A-Z). Dikerjakan pada array indeks
   supaya data asli tidak ikut berpindah. */
void urutkan_nama(void) {
    int urut[MAX];
    int i, j, min, tmp;

    if (jumlah == 0) {
        printf("\nBelum ada data untuk diurutkan.\n");
        return;
    }

    for (i = 0; i < jumlah; i++)
        urut[i] = i;

    for (i = 0; i < jumlah - 1; i++) {
        min = i;
        for (j = i + 1; j < jumlah; j++)
            if (strcmp(nama[urut[j]], nama[urut[min]]) < 0)
                min = j;
        tmp = urut[i];
        urut[i] = urut[min];
        urut[min] = tmp;
    }

    printf("\n===== DIURUTKAN BERDASARKAN NAMA =====\n");
    cetak_header();
    for (i = 0; i < jumlah; i++)
        cetak_baris(urut[i]);
}

/* Rekap: jumlah per status dan persentase barang yang sudah dikembalikan */
void rekap_data(void) {
    int i, hilang = 0, ditemukan = 0, kembali = 0;

    if (jumlah == 0) {
        printf("\nBelum ada data untuk direkap.\n");
        return;
    }

    for (i = 0; i < jumlah; i++) {
        if (status[i] == 1)      hilang++;
        else if (status[i] == 2) ditemukan++;
        else                     kembali++;
    }

    printf("\n===== REKAP DATA =====\n");
    printf("Total laporan      : %d\n", jumlah);
    printf("Barang hilang      : %d\n", hilang);
    printf("Barang ditemukan   : %d\n", ditemukan);
    printf("Sudah dikembalikan : %d\n", kembali);
    printf("Persentase selesai : %.1f%%\n", kembali * 100.0 / jumlah);
}

void tandai_kembali(void) {
    int idx;

    if (jumlah == 0) {
        printf("\nBelum ada data barang.\n");
        return;
    }

    idx = cari_index(baca_angka("\nMasukkan ID barang: ", ID_AWAL, ID_AWAL + MAX - 1));
    if (idx == -1) {
        printf("\nID barang tidak ditemukan.\n");
        return;
    }
    if (status[idx] != 2) {
        printf("\nBarang harus berstatus Ditemukan terlebih dahulu.\n");
        return;
    }

    status[idx] = 3;
    printf("\nStatus berhasil diubah menjadi sudah dikembalikan.\n");
}

/* ================= MAIN ================= */

int main(void) {
    int pilihan;

    do {
        tampilkan_menu();
        pilihan = baca_angka("Pilih menu (1-7): ", 1, 7);

        switch (pilihan) {
            case 1: tambah_laporan();  break;
            case 2: tampilkan_semua(); break;
            case 3: cari_laporan();    break;
            case 4: urutkan_nama();    break;
            case 5: rekap_data();      break;
            case 6: tandai_kembali();  break;
            case 7: printf("\nTerima kasih telah menggunakan program!\n"); break;
        }
    } while (pilihan != 7);

    return 0;
}