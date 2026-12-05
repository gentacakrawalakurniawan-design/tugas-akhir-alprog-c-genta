# Catatan Proses Lost and Found UPI

## Day 1 Tahap 1 (Membuat Topik program)
- **Tanggal:** 28 November 2026
- **Pekerjaan:** mencari serta menentukan Tema dan topik program kemudian menganalisis lebih mendalam lagi apakah program yang saya pilih ini yaitu "LOST and FOUND UPI" bisa membantu menyelesaikan sebuah permasalah yang diberikan. Kemudian di lanjut menyicil untuk membuat kerangka laporan 

## Day 2: Tahap 2 (Rancangan dan progres)
- **Tanggal:** 1 Desember 2026
- **Pekerjaan:** Menyusun Usulan masalah, Rancangan, dan flowchart. Rancangan awal menyimpan data sebagai array of struct (`Laporan data[MAX]`) dengan enum `Status`.
- **Kendala/keputusan:** Pada tahap implementasi dipilih array paralel (`id[]`, `nama[][]`, `lokasi[][]`, `tanggal[][]`, `status[]`) dan bukan array of struct. Alasan pemilihan: [isi alasan]
- **Perubahan:** Rancangan bagian struct belum disesuaikan dengan array paralel. [isi setelah diperbarui]

## Day 3: Tahap 3 (Pembuatan Versi Non-Final)
- **Tanggal:** 2 Desember 2026
- **Pekerjaan:** Menulis versi non-final yang bisa dijalankan dengan fitur tambah laporan, tampilkan semua, dan keluar.
- **Kendala/keputusan:**
  - Menu Keluar bernomor 3, sedangkan loop berhenti pada 7. Akibatnya program tidak berhenti dan mencetak `Terima kasih!` terus-menerus.
  - Memasukkan huruf pada menu membuat `Menu belum tersedia.` berulang tanpa henti, karena `scanf` gagal membaca huruf dan buffer tidak dibersihkan.
  - Tanggal seperti `99-99-9999` diterima tanpa validasi.
  - Status selalu Hilang, dan kolom Status menampilkan angka, bukan teks.
- **Perubahan:**
  - Menu Keluar diubah menjadi 7, dan menu dilengkapi pilihan 1 sampai 7.
  - Input menu diambil dengan `baca_angka` (`baca_baris` + `strtol`).
  - Ditambahkan `tanggal_valid` untuk format, bulan, jumlah hari, dan tahun kabisat.
  - Ditambahkan input jenis laporan dan fungsi `nama_status`.
- **Cuplikan (opsional):**
  - Sebelum: `scanf("%d", &pilihan);`
  - Sesudah: `pilihan = baca_angka("Pilih menu (1-7): ", 1, 7);`

## Day 4: Tahap 4 (Pengembangan Fitur dan Pengujian)
- **Tanggal:** 3 Desember 2026 
- **Pekerjaan:** Menambahkan fitur cari berdasarkan ID, urutkan nama dengan selection sort, rekap data, dan tandai dikembalikan. Menjalankan 13 skenario uji.
- **Kendala/keputusan:** Pengujian menemukan bahwa masukan yang melebihi batas buffer dipotong diam-diam. Tanggal `15-12-2026xyz` diterima sebagai `15-12-2026`, dan nama lebih dari 49 karakter ikut dipotong. Keputusan sementara: perbaikan ditunda dan dicatat sebagai keterbatasan. [ubah jika sudah diperbaiki]
- **Perubahan:** Ditambahkan empat fitur baru. Hasil 13 skenario uji dicatat di laporan, dan seluruhnya sesuai harapan.

## Day 4: Tahap 4 (Penyelesaian Kode Final)
- *Tanggal:* [isi tanggal]
- *Pekerjaan:* Mengembangkan versi non-final menjadi kode final dengan fitur cari berdasarkan ID, urutkan nama, rekap data, dan tandai dikembalikan.
- *Kendala/keputusan:*

## Day 5: Tahap 5 (Penyusunan Dokumen Pengujian)
- **Tanggal:** [isi tanggal]
- **Pekerjaan:** Menyusun tabel kasus uji dan kesimpulan pengujian, lalu menyusun kendala dan perbaikan.
- **Kendala/keputusan:** Tabel awal belum memuat kasus kondisi belum ada data, dan kolomnya belum sesuai template. Kondisi kosong tidak bisa diuji pada program asli karena data awal selalu berisi 5 laporan dan tidak ada fitur hapus.
- **Perubahan:** Kondisi kosong diuji dengan build khusus yang `jumlah`-nya diawali 0, dan catatannya ditulis di tabel. Kolom tabel disesuaikan dengan template (No, Skenario/input, Hasil diharapkan, Hasil aktual, Status, Catatan).