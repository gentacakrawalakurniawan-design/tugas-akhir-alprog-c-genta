
### LAPORAN AKHIR TUGAS INDIVIDU
### SISTEM LOST AND FOUND UPI BERBASIS TERMINAL

Disusun oleh : Genta Cakrawala Kurniawan

Kelas        : MKB 1A

Mata Kuliah  : Algoritma dan Pemrograman C

# BAB I. PENDAHULUAN DAN ANALISIS MASALAH

## 1.1 Latar Belakang dan Bukti Pemahaman Pengguna (Empathize)

Di lingkungan kampus Universitas Pendidikan Indonesia (UPI), aktivitas mobilitas
mahasiswa dan civitas akademika di berbagai fasilitas seperti perpustakaan,
laboratorium komputer, ruang kelas, dan kantin cukup tinggi. Barang pribadi
seperti dompet, botol minum, charger device, tas, atau alat tulis dan lain sebagainya sering kali tertukar, tertinggal, maupun hilang saat berpindah tempat. Tanpa pencatatan
yang terstruktur, barang yang hilang maupun ditemukan berisiko sulit dilacak,
tertukar, atau tidak kembali kepada pemiliknya.

Berdasarkan pengamatan dan pengalaman saya sehari-hari di lingkungan kampus, proses pelaporan dan pelacakan barang hilang atau ditemukan sering kali belum terdokumentasi secara rapi di satu tempat. Untuk menjawab masalah tersebut, dirancang aplikasi berbasis
terminal menggunakan bahasa C yang membantu mencatat laporan barang hilang dan
ditemukan, menampilkan daftar laporan, mencari data berdasarkan ID, mengurutkan
data berdasarkan nama, melihat rekapitulasi status, serta menandai barang yang
sudah dikembalikan.

## 1.2 Tujuan dan Batasan Sistem

Program ini dibangun untuk memenuhi capaian pembelajaran mata kuliah Algoritma
dan Pemrograman C dengan batasan teknis sebagai berikut:
- Menggunakan larik paralel (parallel arrays) dengan kapasitas maksimal MAX = 20
  data dan panjang teks PANJANG = 50 menggunakan enum tanpa makro #define.
- Mengelola status laporan barang dengan kode 1 (Hilang), 2 (Ditemukan), dan
  3 (Sudah dikembalikan), serta menyajikan rekapitulasi jumlah dan persentase
  barang yang telah selesai dikembalikan.
- Menerapkan algoritma Selection Sort (berdasarkan nama barang pada larik indeks)
  dan Linear Search / Sequential Search (berdasarkan ID barang) yang ditulis
  secara mandiri menggunakan struktur percabangan dan perulangan.


# BAB II. RANCANGAN STRUKTUR DATA DAN ALGORITMA

## 2.1 Struktur Data dan Pembagian Fungsi

Setiap laporan barang direpresentasikan menggunakan larik paralel dengan indeks
yang sama merujuk pada satu entri laporan: id[MAX], nama[MAX][PANJANG],
lokasi[MAX][PANJANG], tanggal[MAX][11] (format DD-MM-YYYY), dan status[MAX],
dengan penghitung aktif jumlah (diinisialisasi ke 5 data awal melalui
isiDataContoh).

Alur kerja program dipecah ke dalam fungsi-fungsi mandiri di luar main():
- isiDataContoh (mengisi 5 data simulasi awal laporan barang di lingkungan UPI).
- bacaBaris dan bacaAngka (membaca input baris dan angka dalam rentang tertentu
  secara aman sekaligus membersihkan sisa karakter pada buffer masukan).
- validasiTanggal (memeriksa format DD-MM-YYYY, rentang bulan 1-12, serta
  jumlah hari per bulan termasuk tahun kabisat).
- namaStatus, cetakTabel, dan tampilkanSemua (mengonversi kode status menjadi
  label teks dan mencetak tabel laporan).
- tambahLaporan (menambahkan laporan baru dengan validasi nama, lokasi, format
  tanggal, dan jenis laporan 1 atau 2, serta menetapkan ID otomatis 1001 +
  jumlah).
- cariIndex dan cariLaporan (mencari data laporan berdasarkan ID barang).
- urutkanNama (mengurutkan tampilan laporan berdasarkan nama barang secara
  alfabetis menggunakan larik indeks).
- rekapData (menghitung total laporan, rincian status Hilang/Ditemukan/
  Dikembalikan, serta persentase penyelesaian).
- tandaiKembali (mengubah status barang dari Ditemukan (2) menjadi Sudah
  dikembalikan (3) berdasarkan ID).

## 2.2 Algoritma Selection Sort dan Sequential Search

Pada fungsi urutkanNama, algoritma Selection Sort bekerja pada salinan larik
indeks urut[MAX] (sehingga urutan asli pada larik utama tetap terjaga). Pada
setiap iterasi luar i, program mencari indeks dengan nilai string nama[urut[j]]
terkecil secara leksikografis menggunakan strcmp(...) < 0, lalu menukar posisi
indeks pada larik urut.

Pada fungsi cariIndex (dipanggil oleh cariLaporan dan tandaiKembali), algoritma
Sequential Search / Linear Search memeriksa elemen larik id[i] satu per satu dari
indeks 0 hingga jumlah - 1 hingga menemukan kecocokan dengan ID yang dicari,
atau mengembalikan -1 jika tidak ditemukan.


# BAB III. IMPLEMENTASI DAN RINGKASAN PENGUJIAN


Seluruh kode sumber diimplementasikan pada berkas C dan dikompilasi menggunakan
GCC. Untuk mencegah sisa karakter newline mengganggu pembacaan input berikutnya,
fungsi bacaBaris membaca masukan menggunakan fgets dan membuang sisa karakter
hingga \n atau EOF apabila melebihi kapasitas buffer, sementara bacaAngka
memanfaatkan strtol dan validasi rentang agar masukan non-angka atau di luar
batas ditolak dengan aman.

### Tabel 1. Ringkasan Hasil Pengujian Fungsional Program

| No. | Aspek yang Diuji | Ringkasan Hasil Pengujian | Status |
| :--- | :--- | :--- | :--- |
| 1 | Tampilan Tabel & Tambah Data | 5 data contoh tampil pada tabel awal dan penambahan laporan baru tersimpan sesuai kapasitas maksimal 20 data dengan ID otomatis (1006, dst.). | Berhasil |
| 2 | Penanganan Data Kosong & Penuh | Program menampilkan pesan pemberitahuan yang sesuai saat data kosong (jumlah == 0) maupun saat kapasitas penuh (jumlah == MAX) tanpa runtime error. | Berhasil |
| 3 | Pencarian ID (Linear Search) | Pencarian ID yang tersedia (misalnya 1001) menampilkan detail nama, lokasi, tanggal, dan status, sedangkan ID yang tidak ada menampilkan pesan tidak ditemukan. | Berhasil |
| 4 | Pengurutan Nama (Selection Sort) | Daftar laporan tampil terurut berdasarkan nama barang secara alfabetis tanpa mengubah urutan indeks data aslinya. | Berhasil |
| 5 | Rekap & Tandai Dikembalikan | rekapData menampilkan jumlah per status dan persentase selesai, sedangkan tandaiKembali mengubah status dari Ditemukan menjadi Sudah dikembalikan (dan menolak jika status belum Ditemukan). | Berhasil |


# BAB IV. BATASAN PROGRAM DAN SARAN PENGEMBANGAN


Program yang telah dikembangkan memiliki beberapa batasan yang dapat menjadi
acuan perbaikan pada pengembangan berikutnya:

1. Penyimpanan Sementara (Volatile Memory): Data laporan masih disimpan di
   memori RAM selama program berjalan, sehingga data baru yang ditambahkan atau
   perubahan status akan hilang saat program ditutup. Pengembangan selanjutnya
   dapat menambahkan penyimpanan berkas (fopen, fprintf, fscanf) agar data
   tersimpan permanen.
2. Rentang ID Terbatas pada Kapasitas Awal: Pada cariLaporan dan tandaiKembali,
   masukan ID dibatasi pada rentang 1001 hingga 1000 + MAX, sehingga ID yang
   terbentuk jika ada data terhapus atau batas ID custom dapat disesuaikan lebih
   fleksibel pada pengembangan lanjutan.
3. Pencarian Belum Mendukung Pencarian Parsial / Nama: Pencarian saat ini hanya
   mencocokkan ID secara eksak, sehingga dapat dikembangkan agar pengguna juga
   dapat mencari berdasarkan potongan nama barang atau memfilter berdasarkan
   lokasi dan status.