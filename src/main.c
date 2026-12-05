#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

enum {
    MAX     = 20,
    PANJANG = 50
};

int  id[MAX];
char nama[MAX][PANJANG];
char lokasi[MAX][PANJANG];
char tanggal[MAX][11];
int  status[MAX];
int  jumlah = 0;
void isiDataContoh(int *jumlah);
int bacaBaris(const char *pesan, char *tujuan, int ukuran);
int bacaAngka(const char *pesan, int min, int max);
int validasiTanggal(const char *t);
char *namaStatus(int s);
void cetakTabel(const int *urut);
void tambahLaporan(void);
void tampilkanSemua(void);
int cariIndex(int cari);
void cariLaporan(void);
void urutkanNama(void);
void rekapData(void);
void tandaiKembali(void);

int main() {
    int pilihan = 0;

    isiDataContoh(&jumlah);

    do {
        printf("\n===== LOST AND FOUND UPI =====\n");
        printf("1. Laporkan barang\n2. Tampilkan semua\n3. Cari berdasarkan ID\n");
        printf("4. Urutkan berdasarkan nama\n5. Rekap data\n6. Tandai dikembalikan\n7. Keluar\n");
        pilihan = bacaAngka("Pilih menu (1-7): ", 1, 7);

        if (pilihan == 1) {
            tambahLaporan();
        } else if (pilihan == 2) {
            tampilkanSemua();
        } else if (pilihan == 3) {
            cariLaporan();
        } else if (pilihan == 4) {
            urutkanNama();
        } else if (pilihan == 5) {
            rekapData();
        } else if (pilihan == 6) {
            tandaiKembali();
        } else if (pilihan == 7) {
            printf("Terima kasih!\n");
        }
    } while (pilihan != 7);

    return 0;
}

void isiDataContoh(int *jumlah) {
    id[0] = 1001;
    strcpy(nama[0], "Dompet Hitam");
    strcpy(lokasi[0], "Perpustakaan");
    strcpy(tanggal[0], "01-12-2026");
    status[0] = 1;

    id[1] = 1002;
    strcpy(nama[1], "Botol Minum");
    strcpy(lokasi[1], "Lab Komputer");
    strcpy(tanggal[1], "01-12-2026");
    status[1] = 2;

    id[2] = 1003;
    strcpy(nama[2], "Charger Laptop");
    strcpy(lokasi[2], "Ruang Kelas");
    strcpy(tanggal[2], "30-11-2026");
    status[2] = 1;

    id[3] = 1004;
    strcpy(nama[3], "Payung Biru");
    strcpy(lokasi[3], "Kantin");
    strcpy(tanggal[3], "29-11-2026");
    status[3] = 3;

    id[4] = 1005;
    strcpy(nama[4], "Flashdisk");
    strcpy(lokasi[4], "Laboratorium");
    strcpy(tanggal[4], "01-12-2026");
    status[4] = 2;

    *jumlah = 5;
}

int bacaBaris(const char *pesan, char *tujuan, int ukuran) {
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

int bacaAngka(const char *pesan, int min, int max) {
    char buf[64], *akhir;
    long x;
    while (1) {
        bacaBaris(pesan, buf, sizeof buf);
        x = strtol(buf, &akhir, 10);
        if (buf[0] != '\0' && *akhir == '\0' && x >= min && x <= max)
            return (int)x;
        printf("  [!] Masukkan angka %d sampai %d.\n", min, max);
    }
}

int validasiTanggal(const char *t) {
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

char *namaStatus(int s) {
    if (s == 1) return "Hilang";
    if (s == 2) return "Ditemukan";
    return "Sudah dikembalikan";
}

void cetakTabel(const int *urut) {
    int i;
    printf("%-6s %-20s %-16s %-11s %s\n", "ID", "Nama", "Lokasi", "Tanggal", "Status");
    for (i = 0; i < jumlah; i++) {
        int k = urut[i];
        printf("%-6d %-20s %-16s %-11s %s\n",
               id[k], nama[k], lokasi[k], tanggal[k], namaStatus(status[k]));
    }
}

void tambahLaporan(void) {
    if (jumlah == MAX) {
        printf("Data penuh (maksimal %d laporan).\n", MAX);
        return;
    }
    while (!bacaBaris("Nama barang : ", nama[jumlah], PANJANG))
        printf("  [!] Nama tidak boleh kosong.\n");
    while (!bacaBaris("Lokasi      : ", lokasi[jumlah], PANJANG))
        printf("  [!] Lokasi tidak boleh kosong.\n");

    bacaBaris("Tanggal (DD-MM-YYYY): ", tanggal[jumlah], 11);
    while (!validasiTanggal(tanggal[jumlah])) {
        printf("  [!] Format salah. Gunakan DD-MM-YYYY.\n");
        bacaBaris("Tanggal (DD-MM-YYYY): ", tanggal[jumlah], 11);
    }

    status[jumlah] = bacaAngka("Jenis (1 = Hilang, 2 = Ditemukan): ", 1, 2);
    id[jumlah] = 1001 + jumlah;
    printf("Laporan ditambahkan! ID: %d\n", id[jumlah]);
    jumlah++;
}

void tampilkanSemua(void) {
    int urut[MAX], i;
    if (jumlah == 0) {
        printf("Belum ada laporan.\n");
        return;
    }
    for (i = 0; i < jumlah; i++) urut[i] = i;
    cetakTabel(urut);
}

int cariIndex(int cari) {
    int i;
    for (i = 0; i < jumlah; i++)
        if (id[i] == cari) return i;
    return -1;
}

void cariLaporan(void) {
    int idx;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    idx = cariIndex(bacaAngka("Masukkan ID barang: ", 1001, 1000 + MAX));
    if (idx == -1) {
        printf("Barang tidak ditemukan.\n");
        return;
    }
    printf("Nama    : %s\nLokasi  : %s\nTanggal : %s\nStatus  : %s\n",
           nama[idx], lokasi[idx], tanggal[idx], namaStatus(status[idx]));
}

void urutkanNama(void) {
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
    cetakTabel(urut);
}

void rekapData(void) {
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

void tandaiKembali(void) {
    int idx;
    if (jumlah == 0) {
        printf("Belum ada data.\n");
        return;
    }
    idx = cariIndex(bacaAngka("Masukkan ID barang: ", 1001, 1000 + MAX));
    if (idx == -1)
        printf("ID tidak ditemukan.\n");
    else if (status[idx] != 2)
        printf("Barang harus berstatus Ditemukan dulu.\n");
    else {
        status[idx] = 3;
        printf("Status berhasil diubah.\n");
    }
}
