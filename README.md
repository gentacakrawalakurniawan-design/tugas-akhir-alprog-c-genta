# Lost and Found UPI

Disusun oleh : Genta Cakrawala Kurniawan

Kelas        : MKB 1A

Mata Kuliah  : Algoritma dan Pemrograman C


## Ringkasan

Program berbasis teks untuk mencatat barang hilang dan barang ditemukan di lingkungan kampus UPI. Pengguna bisa menambah laporan, mencari laporan berdasarkan ID, mengurutkan laporan berdasarkan nama, melihat rekap status, dan menandai barang yang sudah dikembalikan.

- **Masalah:** Barang yang hilang di kampus sulit dilacak karena belum ada pencatatan yang rapi.
- **Calon pengguna:** Mahasiswa dan staf kampus yang kehilangan atau menemukan barang.
- **Solusi:** Pencatatan laporan barang sederhana di terminal, dengan fitur pencarian, pengurutan, dan rekap.
- **Batasan:** Lihat bagian [Keterbatasan Program](#keterbatasan-program).

## Daftar Fitur dan Pemetaan Konsep

| Konsep | Lokasi | Keterangan |
|---|---|---|
| Struct | `struct Laporan` | Menyimpan satu laporan utuh: `id`, `nama`, `lokasi`, `tanggal`, dan `status` |
| Array of struct | `daftarLaporan[MAX]` di `main()` | Menyimpan semua laporan. Setiap indeks berisi satu `struct Laporan`. Dikirim ke fungsi lewat parameter `data[]` |
| Fungsi | Seluruh program, misalnya `bacaBaris`, `tambahLaporan`, `cetakTabel` | Setiap fitur dipisah ke fungsi sendiri, data diterima lewat parameter |
| Sorting | `urutkanNama()` | Selection sort berdasarkan nama. Yang diurutkan adalah array indeks `urut[]`, data asli tidak berubah |
| Searching | `cariIndex()`, `cariLaporan()`, `tandaiKembali()` | Linear search berdasarkan ID |
| Validasi input | `bacaAngka()`, `validasiTanggal()` | Memastikan input angka dalam rentang dan format tanggal DD-MM-YYYY benar |

## Fitur Menu

1. Laporkan barang (tambah laporan baru)
2. Tampilkan semua laporan
3. Cari laporan berdasarkan ID
4. Urutkan laporan berdasarkan nama
5. Rekap data (jumlah tiap status dan persentase selesai)
6. Tandai dikembalikan (hanya untuk barang berstatus Ditemukan)
7. Keluar

## Compiler dan Lingkungan Pengujian

- Compiler        : GCC (MSYS2 / MinGW64, mendukung standar C99 ke atas)
- Sistem Operasi  : Windows
- Editor          : Visual Studio Code

## Cara Menjalankan

Program ini berbasis terminal (CLI) dalam bahasa C dan dikompilasi menggunakan GCC.

1. Kompilasi:
   gcc main.c -o lostandfound

2. Jalankan:
   - Windows: .\lostandfound.exe
   - Linux / macOS: ./lostandfound

## Struktur Folder Repositori

```text
tugas-akhir-alprog-c-genta/
├── .gitignore
├── README.md
├── data/
├── docs/
│   ├── image/
│   │   └── Lost and Found UPI.png
│   ├── catatan-proses.md
│   ├── laporan.md
│   ├── penggunaan-ai.md
│   ├── pengujian.md
│   ├── rancangan.md
│   └── usulan-masalah.md
└── src/
    └── main.c

```

## Contoh Penggunaan

```
===== LOST AND FOUND UPI =====
1. Laporkan barang
2. Tampilkan semua
3. Cari berdasarkan ID
4. Urutkan berdasarkan nama
5. Rekap data
6. Tandai dikembalikan
7. Keluar
Pilih menu (1-7): 5
Total: 5 | Hilang: 2 | Ditemukan: 2 | Dikembalikan: 1
Persentase selesai: 20.0%
```

## Keterbatasan Program

- Data hanya disimpan di memori. Semua laporan baru hilang saat program ditutup.
- Maksimal 20

## Video Presentasi

[Klik di sini untuk menonton video presentasi](https://drive.google.com/file/d/1nODB0YIMlA_Snw2fVi1c_VBf_ZuM2erz/view?usp=drive_link)

## Dokumen Lainnya

- [Usulan Masalah](docs/usulan-masalah.md)
- [Rancangan Program](docs/rancangan.md)
- [Laporan Akhir](docs/laporan.md)
- [Pengujian Program](docs/pengujian.md)
- [Catatan Proses](docs/catatan-proses.md)
- [Pernyataan Penggunaan AI](docs/penggunaan-ai.md)

## 11. Video Presentasi

[Video Penjelasan](https://drive.google.com/file/d/1U0fngQhTNicfhWILsMwMzuKNa_MC2y7Z/view?usp=drive_link)
```[cite: 1]

### Opsi Jika Ingin Menambahkan Link Repositori GitHub di Atasnya
Kalau ingin menyertakan tautan utama repositori (tinggal ganti `username` dan `nama-repo`):

```markdown
[Repositori GitHub](https://github.com/username/nama-repo)
