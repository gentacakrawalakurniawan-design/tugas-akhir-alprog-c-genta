# Rancangan Program: Lost and Found

## 1.Rancangan Flowchart
[Flowchart](./image/Lost%20and%20Found%20UPI.drawio.png)

## 2.Rancangan Struct Data
Program menyimpan daftar laporan barang di memori menggunakan array of struct berkapasitas maksimum MAX (20) dan variabel pencacah jumlah.

## 2. Rancangan Struct dan Data

Program menyimpan daftar laporan barang hilang dan ditemukan di memori menggunakan **array of struct** berkapasitas maksimum `MAX` (20) dan variabel pencacah `jumlah` (awalnya `0`).

```c
#define MAX 20

typedef enum {
    HILANG       = 1,
    DITEMUKAN    = 2,
    DIKEMBALIKAN = 3
} Status;

typedef struct {
    int    id;              /* ID unik laporan, dimulai dari 1001 */
    char   nama[50];        /* nama barang */
    char   lokasi[50];      /* tempat barang hilang atau ditemukan */
    char   tanggal[11];     /* format DD-MM-YYYY, 10 karakter + '\0' */
    Status status;          /* HILANG / DITEMUKAN / DIKEMBALIKAN */
} Laporan;

Laporan data[MAX];   /* menyimpan semua laporan selama program berjalan */
int     jumlah = 0;  /* jumlah laporan yang sudah terisi */
```

- `data[MAX]` menyimpan laporan dari indeks `0` sampai `jumlah - 1`.
- `jumlah` menandai sampai indeks mana array terisi, sehingga loop tidak membaca sel yang kosong.
- ID tidak disimpan dalam array terpisah. Laporan baru mendapat ID `1001 + jumlah`.


## 3.Daftar Fungsi
- Baca baris(pesan, tujuan, ukuran): membaca satu baris teks dengan aman dan membuang sisa input yang terlalu panjang, lalu mengembalikan panjang teks.
- Baca angka(pesan, min, max): membaca bilangan bulat dalam rentang min sampai max dan mengulang jika input tidak valid.
tanggal valid(t): memeriksa format DD-MM-YYYY, bulan 1 sampai 12, dan jumlah hari sesuai bulan termasuk tahun kabisat. Mengembalikan 1 jika valid dan 0 jika tidak.
- Nama status(s): mengubah kode status menjadi teks yang mudah dibaca, yaitu Hilang, Ditemukan, atau Sudah dikembalikan.
- Cetak tabel(urut): mencetak tabel laporan sesuai urutan indeks yang diberikan.
- Tambah laporan(): meminta data barang baru, memvalidasi tanggal, lalu menambahkannya ke akhir array dengan ID 1001 + jumlah.
- Tampilkan semua(): menampilkan seluruh laporan sesuai urutan input.
- Cari index(cari): mencari posisi laporan berdasarkan ID dengan linear search, lalu mengembalikan indeksnya atau -1 jika tidak ditemukan.
- Cari laporan(): meminta ID barang dan menampilkan detail laporannya.
- Urutkan nama(): menampilkan laporan terurut berdasarkan nama memakai selection sort pada array indeks, sehingga urutan data asli tidak berubah.
- Rekap data(): menghitung jumlah laporan tiap status dan persentase barang yang sudah dikembalikan.
- Tandai kembali(): mengubah status laporan dari DITEMUKAN menjadi DIKEMBALIKAN.
- Main(): menampilkan menu utama dan memanggil fungsi sesuai pilihan pengguna sampai memilih keluar, lalu mengembalikan 0.

## 4.Kode Non Final

```c
#include <stdio.h>
#include <string.h>

#define MAX     20
#define PANJANG 50

typedef enum {
    HILANG       = 1,
    DITEMUKAN    = 2,
    DIKEMBALIKAN = 3
} Status;

typedef struct {
    int    id;
    char   nama[PANJANG];
    char   lokasi[PANJANG];
    char   tanggal[11];
    Status status;
} Laporan;

Laporan data[MAX];
int     jumlah = 0;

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

void tambah_laporan(void) {
    Laporan *l;
    if (jumlah == MAX) {
        printf("Data penuh (maksimal %d laporan).\n", MAX);
        return;
    }
    l = &data[jumlah];
    while (!baca_baris("Nama barang : ", l->nama, PANJANG))
        printf("  [!] Nama tidak boleh kosong.\n");
    while (!baca_baris("Lokasi      : ", l->lokasi, PANJANG))
        printf("  [!] Lokasi tidak boleh kosong.\n");
    baca_baris("Tanggal (DD-MM-YYYY): ", l->tanggal, 11);

    l->id = 1001 + jumlah;
    l->status = HILANG;
    jumlah++;
    printf("Laporan ditambahkan! ID: %d\n", l->id);
}

void tampilkan_semua(void) {
    int i;
    if (jumlah == 0) {
        printf("Belum ada laporan.\n");
        return;
    }
    printf("%-6s %-20s %-16s %-11s %s\n", "ID", "Nama", "Lokasi", "Tanggal", "Status");
    for (i = 0; i < jumlah; i++)
        printf("%-6d %-20s %-16s %-11s %d\n",
               data[i].id, data[i].nama, data[i].lokasi,
               data[i].tanggal, data[i].status);
}

int main(void) {
    int pilihan = 0;
    do {
        printf("\n===== LOST AND FOUND UPI =====\n");
        printf("1. Laporkan barang\n2. Tampilkan semua\n3. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);
        getchar();

        switch (pilihan) {
            case 1: tambah_laporan();  break;
            case 2: tampilkan_semua(); break;
            case 3: printf("Terima kasih!\n"); break;
            default: printf("Menu belum tersedia.\n");
        }
    } while (pilihan != 7);
    return 0;
}






