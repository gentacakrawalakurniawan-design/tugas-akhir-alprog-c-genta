# Pengujian Program: Lost and Found UPI

## 1. Ringkasan Hasil Kompilasi

Program berhasil dikompilasi menggunakan perintah `gcc -Wall -Wextra Main.c -o lostfound` tanpa pesan *error* maupun *warning*.

## 2. Tabel Kasus Uji (13 Skenario)
| No | Skenario / input | Hasil diharapkan | Hasil aktual | Status | Catatan |
|----|------------------|------------------|--------------|--------|---------|
| 1 | Alur normal: tampilkan data awal. Input: menu `2` | Menampilkan 5 laporan awal (ID 1001–1005) dengan kolom ID, Nama, Lokasi, Tanggal, Status | Menampilkan 5 laporan awal sesuai harapan | Berhasil | Alur normal, masukan valid |
| 2 | Alur normal: tambah laporan valid. Input: menu `1`, Nama `Kunci Motor`, Lokasi `Kantin`, Tanggal `15-12-2026`, Jenis `1`, lalu menu `2` | Muncul `Laporan ditambahkan! ID: 1006`. Laporan 1006 tampil di tabel dengan status Hilang | Muncul `Laporan ditambahkan! ID: 1006`. Tabel menampilkan `1006 Kunci Motor Kantin 15-12-2026 Hilang` | Berhasil | Alur normal, masukan valid |
| 3 | Kondisi belum ada data. Input: menu `2`, `3`, `4`, `5`, `6`, lalu `7` | Menu 2 menampilkan `Belum ada laporan.`. Menu 3, 4, 5, 6 menampilkan `Belum ada data.` tanpa meminta input. Program keluar normal | Sesuai harapan: `Belum ada laporan.`, lalu empat kali `Belum ada data.`. Program keluar dengan `Terima kasih!` | Berhasil | Diuji dengan build khusus `int jumlah = 0;` karena program asli selalu berisi 5 data awal |
| 4 | Validasi nama dan lokasi kosong. Input: menu `1`, Nama kosong (Enter) lalu `Kunci Motor`, Lokasi kosong (Enter) lalu `Kantin` | Muncul `[!] Nama tidak boleh kosong.` dan `[!] Lokasi tidak boleh kosong.`. Prompt diulang, lalu laporan tersimpan dengan ID 1006 | Sesuai harapan. Laporan tersimpan dengan ID 1006 | Berhasil | Validasi input |
| 5 | Validasi format tanggal. Input tanggal: `2026-12-15`, `31-02-2026`, `29-02-2026`, lalu `29-02-2028` | Tiga tanggal pertama ditolak dengan `[!] Format salah. Gunakan DD-MM-YYYY.`. `29-02-2028` diterima karena tahun kabisat | Sesuai harapan. Tiga kali pesan `[!] Format salah...`, lalu `29-02-2028` diterima | Berhasil | Validasi tanggal dan kabisat |
| 6 | Validasi jenis laporan. Input jenis: `3`, `abc`, lalu `2` | Dua input pertama ditolak dengan `[!] Masukkan angka 1 sampai 2.`. Input `2` diterima, laporan berstatus Ditemukan | Sesuai harapan. Laporan 1006 berstatus Ditemukan | Berhasil | Validasi jenis |
| 7 | Batas data penuh (MAKS 20). Input: tambah 15 laporan lewat menu `1` (dari 5 menjadi 20), lalu menu `1` sekali lagi | Laporan terakhir ID 1020. Menu 1 berikutnya menampilkan `Data penuh (maksimal 20 laporan).` tanpa meminta input | Sesuai harapan. ID terakhir 1020, lalu `Data penuh (maksimal 20 laporan).` | Berhasil | Batas kapasitas |
| 8 | Pencarian data ditemukan. Input: menu `3`, ID `1003` | Nama `Charger Laptop`, Lokasi `Ruang Kelas`, Tanggal `30-11-2026`, Status `Hilang` | Sesuai harapan | Berhasil | Linear search, data ditemukan |
| 9 | Pencarian data tidak ditemukan. Input: menu `3`, ID `999`, lalu ID `1009` | `999` ditolak dengan `[!] Masukkan angka 1001 sampai 1020.`. `1009` menampilkan `Barang tidak ditemukan.` | Sesuai harapan | Berhasil | Linear search, data tidak ditemukan |
| 10 | Pengurutan dari urutan awal yang belum teratur. Urutan awal: Dompet Hitam, Botol Minum, Charger Laptop, Payung Biru, Flashdisk. Input: menu `4` | Tabel diurutkan berdasarkan nama: Botol Minum, Charger Laptop, Dompet Hitam, Flashdisk, Payung Biru | Sesuai harapan | Berhasil | Selection sort |
| 11 | Rekap sebelum dan sesudah tandai dikembalikan. Input: menu `5`, lalu menu `6` ID `1002`, lalu menu `5` | Rekap awal: `Total: 5 \| Hilang: 2 \| Ditemukan: 2 \| Dikembalikan: 1` dan `Persentase selesai: 20.0%`. Setelah diubah: `Status berhasil diubah.`, rekap `Ditemukan: 1 \| Dikembalikan: 2` dan `40.0%` | Sesuai harapan | Berhasil | Validasi status berubah |
| 12 | Validasi tandai dikembalikan. Input ID: `1001` (Hilang), `1004` (sudah dikembalikan), lalu `1009` | `1001` dan `1004` ditolak dengan `Barang harus berstatus Ditemukan dulu.`. `1009` menampilkan `ID tidak ditemukan.` | Sesuai harapan | Berhasil | Validasi status |
| 13 | Validasi input menu. Input: `9`, `abc`, Enter kosong, `0`, lalu `7` | Empat input pertama ditolak dengan `[!] Masukkan angka 1 sampai 7.`. Input `7` menampilkan `Terima kasih!` | Sesuai harapan. Tidak ada crash atau infinite loop | Berhasil | Validasi menu |


## 3. Kesimpulan Pengujian

Program Lost and Found UPI berhasil dikompilasi dengan `gcc -Wall -Wextra main.c -o lostfound` tanpa pesan error maupun warning. Dari 13 skenario uji yang dijalankan, seluruhnya menghasilkan keluaran sesuai harapan. Tidak ada skenario yang menyebabkan program crash atau masuk infinite loop.

Pengujian mencakup:
- **Alur normal:** menampilkan data awal, menambah laporan dengan masukan valid, dan mengubah status laporan menjadi dikembalikan.
- **Kondisi belum ada data:** setiap menu menampilkan pesan `Belum ada laporan.` atau `Belum ada data.` tanpa crash. Pengujian ini dilakukan pada build khusus dengan jumlah data awal 0, karena program asli selalu berisi 5 data awal dan tidak memiliki fitur hapus.
- **Pencarian dan pengurutan:** pencarian data yang ditemukan dan yang tidak ditemukan berjalan benar. Pengurutan berdasarkan nama menghasilkan urutan alfabetis dari data awal yang belum teratur.
- **Validasi masukan:** nama dan lokasi kosong, format dan tahun kabisat pada tanggal, jenis laporan, rentang angka menu, ID di luar rentang, batas maksimal 20 laporan, serta validasi status pada menu tandai dikembalikan.

Keterbatasan pengujian: masukan dikirim secara berurutan dari berkas teks, bukan diketik manual di terminal. Pengujian ini juga belum mencakup nama atau lokasi yang lebih dari 49 karakter, karena panjang maksimumnya tidak diuji secara khusus.

