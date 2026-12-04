# Pengujian Program: Lost and Found UPI

## 1. Ringkasan Hasil Kompilasi

Program berhasil dikompilasi menggunakan perintah `gcc -Wall -Wextra Main.c -o lostfound` tanpa pesan *error* maupun *warning*.

## 2. Tabel Kasus Uji (9 Skenario)

| No | Skenario & Kategori | Langkah / Input Pengujian | Hasil yang Diharapkan | Hasil Aktual & Status |
|---|---|---|---|---|
| 1 | Alur normal (tampilkan data awal) | Jalankan program, pilih menu `2` (Tampilkan semua). | Tabel menampilkan 5 laporan awal: 1001 Dompet Hitam, 1002 Botol Minum, 1003 Charger Laptop, 1004 Payung Biru, 1005 Flashdisk. | |
| 2 | Tambah laporan dengan data valid | Pilih menu `1`, masukkan Nama `Kunci Motor`, Lokasi `Kantin`, Tanggal `05-12-2026`, Jenis `1`. Lalu pilih menu `2`. | Muncul "Laporan ditambahkan! ID: 1006". Tabel menampilkan 6 laporan, termasuk Kunci Motor dengan status Hilang. | |
| 3 | Validasi tanggal tidak valid | Pilih menu `1`, masukkan Nama `Tas`, Lokasi `Kelas`, Tanggal `31-02-2026`, lalu `05-12-2026`, Jenis `2`. | Tanggal `31-02-2026` ditolak dengan "Format salah. Gunakan DD-MM-YYYY." Tanggal `05-12-2026` diterima. | |
| 4 | Kondisi belum ada data | Jalankan program dengan `jumlah = 0` (tanpa data awal), lalu pilih menu `2`. | Muncul "Belum ada laporan." | |
| 5 | Pencarian dengan data ditemukan | Pilih menu `3`, masukkan ID `1002`. | Nama: Botol Minum, Lokasi: Lab Komputer, Tanggal: 01-12-2026, Status: Ditemukan. | |
| 6 | Pencarian dengan data tidak ditemukan | Pilih menu `3`, masukkan ID `1015`. | Muncul "Barang tidak ditemukan." | |
| 7 | Pengurutan dari urutan awal yang belum teratur | Pilih menu `4`. | Urutan nama: Botol Minum, Charger Laptop, Dompet Hitam, Flashdisk, Payung Biru. | |
| 8 | Rekap data | Pilih menu `5`. | Total: 5 \| Hilang: 2 \| Ditemukan: 2 \| Dikembalikan: 1. Persentase selesai: 20.0%. | |
| 9 | Tandai dikembalikan | Pilih menu `6`, masukkan ID `1001` (Hilang), lalu ID `1002` (Ditemukan). | ID 1001 ditolak dengan "Barang harus berstatus Ditemukan dulu." ID 1002 berhasil dengan "Status berhasil diubah.". | |

## 3. Kesimpulan Pengujian