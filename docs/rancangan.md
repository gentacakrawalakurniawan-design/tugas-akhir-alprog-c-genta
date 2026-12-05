# Rancangan Program: Lost and Found

## 1. Rancangan Flowchart
[Flowchart](./image/Lost%20and%20Found%20UPI.drawio.png)

## 2.Rancangan Struct Data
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
```
## 5.Kendala dan upaya

Berikut rincian kendala yang ditemui selama pengerjaan proyek **Lost and Found**, beserta akar penyebab dan langkah perbaikannya:

### 1. *Infinite loop* saat memilih menu Keluar (Pengujian kode non-final)
- **Kendala:** Memilih menu `3` (Keluar) membuat program terus mencetak `Terima kasih!` tanpa berhenti—tercatat lebih dari 10 juta kali dalam 2 detik saat diuji.
- **Penyebab:** Nomor opsi keluar di menu (`3`) tidak selaras dengan kondisi perulangan `while (pilihan != 7)` pada `main()`.
- **Upaya perbaikan:** Opsi Keluar dipindahkan ke nomor `7`, menu dilengkapi menjadi pilihan `1` sampai `7`, dan kondisi loop disesuaikan menjadi `while (pilihan != 7)`.

### 2. *Infinite loop* saat memasukkan huruf pada menu (Pengujian kode non-final)
- **Kendala:** Memasukkan huruf pada menu membuat pesan `Menu belum tersedia.` tercetak terus-menerus—hampir 8 juta kali dalam 2 detik saat pengujian.
- **Penyebab:** `scanf("%d")` gagal memproses karakter non-angka, sehingga nilai `pilihan` tidak berubah dan sisa karakter yang tidak valid tertinggal di *input buffer*.
- **Upaya perbaikan:** Ditambahkan fungsi `baca_angka()` yang membaca input menggunakan `baca_baris()` lalu mengonversinya lewat `strtol()`, serta mengulang prompt sampai angka yang valid diberikan.

### 3. Tanggal tidak valid lolos pemeriksaan (Pembuatan kode non-final)
- **Kendala:** Input tanggal seperti `99-99-9999` diterima program tanpa penolakan.
- **Penyebab:** Belum tersedia fungsi validasi tanggal pada kode non-final.
- **Upaya perbaikan:** Dibuat fungsi `tanggal_valid()` untuk mengecek format `DD-MM-YYYY`, bulan `1`–`12`, jumlah hari sesuai bulan, dan aturan tahun kabisat.

### 4. Status selalu `Hilang` dan tercetak sebagai angka (Pembuatan kode non-final)
- **Kendala:** Status laporan selalu bernilai awal `Hilang`, dan kolom status menampilkan angka (`1`) alih-alih teks yang mudah dibaca.
- **Penyebab:** Belum ada pilihan jenis laporan saat input data, serta belum ada fungsi untuk menerjemahkan kode status menjadi label teks.
- **Upaya perbaikan:** Ditambahkan input jenis laporan (`1` atau `2`) saat entri data dan fungsi `nama_status()` untuk mengubah kode status menjadi teks (`Hilang`, `Ditemukan`, atau `Sudah dikembalikan`).

### 5. Fitur utama belum lengkap (Pengembangan fitur)
- **Kendala:** Versi non-final baru memiliki fitur tambah laporan, tampilkan semua laporan, dan keluar.
- **Penyebab:** Fitur pencarian, pengurutan, rekapitulasi, dan penandaan barang dikembalikan belum dikerjakan pada tahap awal.
- **Upaya perbaikan:** Ditambahkan `cari_index()` (*linear search*) dan `cari_laporan()`, `urutkan_nama()` (*selection sort* pada array indeks agar urutan data asli tidak berubah), `rekap_data()`, serta `tandai_kembali()`.

### 6. Inkonsistensi struktur data antara rancangan dan kode final (Penyusunan rancangan)
- **Kendala:** Rancangan awal menggunakan *array of struct* (`Laporan data[MAX]`) dan `enum Status`, sedangkan implementasi kode final memakai *array paralel* (`id[]`, `nama[][]`, `lokasi[][]`, `tanggal[][]`, `status[]`).
- **Penyebab:** Bagian rancangan ditulis sebelum implementasi selesai dan belum disesuaikan dengan keputusan struktur data akhir.
- **Upaya perbaikan:** Menentukan salah satu opsi—memperbarui rancangan agar sesuai dengan *array paralel* atau mengubah kode final ke *array of struct*—dan menuliskan alasan pemilihannya di laporan.

### 7. Input melebihi batas terpotong diam-diam (Pengujian kode final)
- **Kendala:** Masukan tanggal seperti `15-12-2026xyz` diterima dan tersimpan sebagai `15-12-2026`, serta nama lebih dari 49 karakter ikut terpotong tanpa pemberitahuan.
- **Penyebab:** `baca_baris()` memotong teks sesuai ukuran buffer tanpa mendeteksi kelebihan karakter, sehingga `tanggal_valid()` hanya memeriksa hasil potongan.
- **Upaya perbaikan:** Menolak input yang melebihi batas panjang dan meminta pengguna mengetik ulang data (masih perlu diterapkan pada kode final).

---

## Ringkasan Status Kendala

| No | Tahap | Kendala Singkat | Status |
|----|-------|-----------------|--------|
| 1 | Pengujian kode non-final | *Infinite loop* saat memilih menu Keluar (`3`) | Sudah diperbaiki |
| 2 | Pengujian kode non-final | *Infinite loop* saat memasukkan huruf pada menu | Sudah diperbaiki |
| 3 | Pembuatan kode non-final | Tanggal tidak valid (seperti `99-99-9999`) lolos | Sudah diperbaiki |
| 4 | Pembuatan kode non-final | Status selalu `Hilang` dan tampil sebagai angka | Sudah diperbaiki |
| 5 | Pengembangan fitur | Fitur cari, urutkan, rekap, dan tandai kembali belum ada | Sudah diperbaiki |
| 6 | Penyusunan rancangan | *Array of struct* (rancangan) vs *array paralel* (kode final) | Perlu keputusan |
| 7 | Pengujian kode final | Input melebihi batas terpotong tanpa pemberitahuan | Belum diperbaiki |

