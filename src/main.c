#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX     20
#define PANJANG 50

/* Array paralel: indeks yang sama = satu laporan. status: 1 Hilang, 2 Ditemukan, 3 Dikembalikan */
int  id[MAX]              = {1001, 1002, 1003, 1004, 1005};
char nama[MAX][PANJANG]   = {"Dompet Hitam", "Botol Minum", "Charger Laptop", "Payung Biru", "Flashdisk"};
char lokasi[MAX][PANJANG] = {"Perpustakaan", "Lab Komputer", "Ruang Kelas", "Kantin", "Laboratorium"};
char tanggal[MAX][11]     = {"01-12-2026", "01-12-2026", "30-11-2026", "29-11-2026", "01-12-2026"};
int  status[MAX]          = {1, 2, 1, 3, 2};
int  jumlah = 5;

/* ===== INPUT ===== */

/* Baca satu baris, buang sisa jika terlalu panjang. Mengembalikan panjang teks. */
int baca_baris(const char *pesan, char *tujuan, int ukuran) {
    char buf[128];
    int c;
    printf("%s", pesan);
    fgets(buf, sizeof buf, stdin);
    if (!strchr(buf, '\n'))
        while ((c = getchar()) != '\n' && c != EOF);
    buf[strcspn(buf, "\n")] = '\0';
    strncpy(tujuan, buf, ukuran - 1);
    tujuan[ukuran - 1] = '\0';
    return strlen(tujuan);
}

/* Baca bilangan bulat dalam rentang min..max */
int baca_angka(const char *pesan, int min, int max) {
    char buf[64], *akhir;
    long x;
    while (1) {
        baca_baris(pesan, buf, sizeof buf);
        x = strtol(buf, &akhir, 10);
        if (buf[0] != '\0' && *akhir == '\0' && x >= min && x <= max)
            return (int)x;
        printf("  [!] Masukkan angka %d sampai %d.\n", min, max);
    }
}

/* Cek format DD-MM-YYYY, bulan 1-12, dan jumlah hari sesuai bulan (termasuk kabisat) */
int tanggal_valid(const char *t) {
    static const int hari[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    int i, d, m, y;

    if (strlen(t) != 10 || t[2] != '-' || t[5] != '-')
        return 0;
    for (i = 0; i < 10; i++)
        if (i != 2 && i != 5 && !isdigit((unsigned char)t[i]))
            return 0;

    d = atoi(t);
    m = atoi(t + 3);
    y = atoi(t + 6);
    if (m < 1 || m > 12)
        return 0;
    if (m == 2 && ((y % 4 == 0 && y % 100 != 0) || y % 400 == 0))
        return d >= 1 && d <= 29;
    return d >= 1 && d <= hari[m - 1];
}

/* ===== TAMPILAN ===== */

char *nama_status(int s) {
    if (s == 1) return "Hilang";
    if (s == 2) return "Ditemukan";
    return "Sudah dikembalikan";
}

/* Cetak tabel sesuai urutan indeks di array urut */
void cetak_tabel(const int *urut) {
    int i;
    printf("%-6s %-20s %-16s %-11s %s\n", "ID", "Nama", "Lokasi", "Tanggal", "Status");
    for (i = 0; i < jumlah; i++) {
        int k = urut[i];
        printf("%-6d %-20s %-16s %-11s %s\n",
               id[k], nama[k], lokasi[k], tanggal[k], nama_status(status[k]));
    }
}

/* ===== FITUR ===== */

void tambah_laporan(void) {
    if (jumlah == MAX) {
        printf("Data penuh (maksimal %d laporan).\n", MAX);
        return;
    }
    while (!baca_baris("Nama barang : ", nama[jumlah], PANJANG))
        printf("  [!] Nama tidak boleh kosong.\n");
    while (!baca_baris("Lokasi      : ", lokasi[jumlah], PANJANG))
        printf("  [!] Lokasi tidak boleh kosong.\n");

    baca_baris("Tanggal (DD-MM-YYYY): ", tanggal[jumlah], 11);
    while (!tanggal_valid(tanggal[jumlah])) {
        printf("  [!] Format salah. Gunakan DD-MM-YYYY.\n");
        baca_baris("Tanggal (DD-MM-YYYY): ", tanggal[jumlah], 11);
    }

    status[jumlah] = baca_angka("Jenis (1 = Hilang, 2 = Ditemukan): ", 1, 2);
    id[jumlah] = 1001 + jumlah;
    printf("Laporan ditambahkan! ID: %d\n", id[jumlah]);
    jumlah++;
}

void tampilkan_semua(void) {
    int urut[MAX], i;
    if (jumlah == 0) {
        printf("Belum ada laporan.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) urut[i] = i;
    cetak_tabel(urut);
}

/* Linear search: mengembalikan indeks atau -1 */
int cari_index(int cari) {
    int i;
    for (i = 0; i < jumlah; i++)
        if (id[i] == cari) return i;
    return -1;
}

void cari_laporan(void) {
    int idx;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    idx = cari_index(baca_angka("Masukkan ID barang: ", 1001, 1000 + MAX));
    if (idx == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    printf("Nama    : %s\nLokasi  : %s\nTanggal : %s\nStatus  : %s\n",
           nama[idx], lokasi[idx], tanggal[idx], nama_status(status[idx]));
}

/* Selection sort berdasarkan nama, dikerjakan pada array indeks */
void urutkan_nama(void) {
    int urut[MAX], i, j, min, tmp;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) urut[i] = i;
    for (i = 0; i < jumlah - 1; i++) {
        min = i;
        for (j = i + 1; j < jumlah; j++)
            if (strcmp(nama[urut[j]], nama[urut[min]]) < 0) min = j;
        tmp = urut[i]; urut[i] = urut[min]; urut[min] = tmp;
    }
    cetak_tabel(urut);
}

void rekap_data(void) {
    int i, hilang = 0, ditemukan = 0, kembali = 0;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) {
        if (status[i] == 1)      hilang++;
        else if (status[i] == 2) ditemukan++;
        else                     kembali++;
    }
    printf("Total: %d | Hilang: %d | Ditemukan: %d | Dikembalikan: %d\n",
           jumlah, hilang, ditemukan, kembali);
    printf("Persentase selesai: %.1f%%\n", kembali * 100.0 / jumlah);
}

void tandai_kembali(void) {
    int idx;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    idx = cari_index(baca_angka("Masukkan ID barang: ", 1001, 1000 + MAX));
    if (idx == -1)
        printf("ID tidak ditemukan.\n");
    else if (status[idx] != 2)
        printf("Barang harus berstatus Ditemukan dulu.\n");
    else {
        status[idx] = 3;
        printf("Status berhasil diubah.\n");
    }
}

/* ===== MAIN ===== */

int main(void) {
    int pilihan;
    do {
        printf("\n===== LOST AND FOUND UPI =====\n");
        printf("1. Laporkan barang\n2. Tampilkan semua\n3. Cari berdasarkan ID\n");
        printf("4. Urutkan berdasarkan nama\n5. Rekap data\n6. Tandai dikembalikan\n7. Keluar\n");
        pilihan = baca_angka("Pilih menu (1-7): ", 1, 7);

        switch (pilihan) {
            case 1: tambah_laporan();  break;
            case 2: tampilkan_semua(); break;
            case 3: cari_laporan();    break;
            case 4: urutkan_nama();    break;
            case 5: rekap_data();      break;
            case 6: tandai_kembali();  break;
            case 7: printf("Terima kasih!\n"); break;
        }
    } while (pilihan != 7);
    return 0;
}