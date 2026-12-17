# Checklist wajib sebelum manuskrip dikirim

Item berikut belum dapat dipastikan dari dua PDF sumber dan perlu dilengkapi oleh tim.

- [ ] Email institusi penulis korespondensi.
- [ ] Konfirmasi alamat afiliasi resmi dan urutan final nama penulis.
- [ ] Model board ESP32-CAM secara tepat (misalnya AI Thinker atau varian lain), pinout final, dan versi firmware.
- [ ] Konfirmasi apakah modul OV2640 memiliki IR-cut filter, dilepas, atau tidak; lampirkan uji respons terhadap panjang gelombang LED. Jangan menyebutnya kamera IR-sensitive tanpa verifikasi.
- [ ] Nomor model, panjang gelombang, daya optik/arus nominal, dan datasheet LED IR. Jangan mengasumsikan 850 nm jika belum tertera pada komponen/datasheet.
- [ ] Definisi titik acuan jarak pada Tabel pengamatan LED: mata pengamat-ke-susunan LED atau perangkat-ke-objek. Data tidak boleh diinterpretasikan sebelum definisi ini jelas.
- [ ] Verifikasi apakah data jumlah LED yang terlihat berasal dari mata langsung, kamera HP, atau metode lain; bedakan observasi cahaya merah samar dari verifikasi emisi IR.
- [ ] Citra mentah delapan file dan metadata: jarak, sudut, kondisi pencahayaan, resolusi, fokus, eksposur, dan nama objek/subjek.
- [ ] Notebook Google Colab asli: clip limit, tile grid size, konversi grayscale, rumus indeks kontras, dan versi library. Nilai dalam artikel harus dihitung ulang jika setting berbeda.
- [ ] Jumlah objek/subjek citra, apakah citra tangan berasal dari anggota tim/relawan, prosedur persetujuan, dan izin penggunaan citra.
- [ ] Log pengujian tegangan, arus, kapasitas baterai, tegangan awal/akhir, definisi akhir uji baterai, serta tiga atau lebih ulangan tambahan.
- [ ] Definisi pengukuran delay (mulai/akhir stopwatch), perangkat klien, dan kondisi Wi-Fi.
- [ ] Tambahkan skema rangkaian final dan detail jalur catu daya dari dokumen BM100/BM200/BM300 jika tersedia.
- [ ] Periksa ulang semua angka di CSV terhadap log asli dan ekspor grafik dari notebook.
- [ ] Minta review pembimbing dan pastikan status HKI sebelum membuat repositori publik.

## Peringatan isi artikel
Naskah saat ini adalah draft berbasis progres. Hindari klaim “akurasi deteksi vena”, “validasi klinis”, atau “siap digunakan untuk venipuncture” karena belum ada gold standard/ground-truth vena dalam data yang tersedia.
