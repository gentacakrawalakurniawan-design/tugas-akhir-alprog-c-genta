# Usulan Masalah: Lost and Found UPI

## 1. Konteks dan pengguna
Program ini ditunjukan bagi mahasiswa ataupun masyarakat di lingkungan kampus  UPI Purwakarta, Khususnya di perpustakaan, lab komputer, ruang kelas, dan kantin yang berhubungan dengan barang hilang dan barang temuan. pengguna utamanya adalah mahasiswa yang suka teledor atau lupa ketika ia membawa suatu barang dan masyarakat UPI atau mahasiswa yang menemukan dan mencatat barang tersebut

## 2. Masalah dan cara saat ini
Barang yang hilang di kampus terkadang sering sulit kembali ke pemiliknya karena laporan barang hilang dan temuan tersebar di grub chat dan terkadang hanya di ingat oleh orang yang melihatnya. Selama ini pencatatan dilakukan secara manual dan tidak terpusat, Sehingga pemilik dan penemu barang sulit saling terhubung. Tidak ada cara mudah untuk melihat daftar barang yang belum dikembalikan atau mencari satu laporan secara cepat

## 3. Bukti empathize
Dari hasil pengamatan saya sendiri saya mendapati bahwa banyak teman terdekat saya yang suka lupa dan teledor terhadap barang bawaannya. Entah itu tertinggal, lupa menaruh dan sebagainya kasus tersebut tidak hanya di alami teman saya saja bahkan saya sendiri juga sering pendapati kasus yang serupa. Dan untuk mencari dan menemukannya kita harus menginformaskan ke grup chat dan terkadang chat kita suka tertimbun oleh bahasan-bahasan lain sehingga hal tersebut dapat menyulitkan pemilik dan penemu barang untuk bertemu.

## 4. Solusi dan manfaat
Lost and Found UPI adalah suatu program terminal berbahasa C untuk mencatat laporan barang yang hilang dan barang temuan. Pengguna dapat menambah laporan, menampilkan semua laporan, mencari barang berdasarkan ID, mengurutkan laporan berdasarkan nama, melihat rekap jumlah per status, dan menandai barang yang sudah dikembalikan. Manfaatnya, pengguna bisa melihat status barang dengan cepat, dan bisa mengetahui berapa barang yang belum selesai.

## 6. Batasan
Program hanya bisa dijalankan di terminal, jadi tidak ada tampilan grafis yang memudahkan pengguna memilih menu. Semua laporan disimpan sementara di memori, sehingga begitu program ditutup, seluruh data akan hilang. Kapasitasnya dibatasi 20 laporan, dan tidak ada fitur login, unggah foto barang, atau pengiriman notifikasi kepada pemilik barang. Pengecekan tanggal hanya memastikan format DD-MM-YYYY, belum memastikan apakah tanggal tersebut benar-benar ada di kalender.

## 7.Rencana data, sorting,dan seaching

- Data: Array of struct Barang berkapasitas 20, dengan atribut ID, nama barang, lokasi, tanggal, dan status (1 = hilang, 2 = ditemukan, 3 = sudah dikembalikan). Disediakan 5 data contoh yang sudah dianonimkan untuk demonstrasi.

- Sorting: Selection Sort mengurutkan laporan berdasarkan nama barang dari A ke Z. Dipilih karena mudah dijelaskan dan cukup untuk data berkapasitas 20.

- Searching: Linear Search mencari laporan berdasarkan ID. Dipilih karena data belum tentu terurut berdasarkan ID, sehingga Binary Search tidak sesuai tanpa pengurutan tambahan.