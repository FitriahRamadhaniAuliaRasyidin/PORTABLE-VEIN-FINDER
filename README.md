# PORTABLE VEIN FINDER

**Rancang Bangun Portable Vein Finder Berbasis ESP32-CAM dengan Teknologi Infrared (IR) untuk Visualisasi Pembuluh Darah**

---

## 1. Deskripsi Proyek

Portable Vein Finder merupakan proyek pengembangan perangkat portabel yang dirancang untuk membantu proses visualisasi pembuluh darah dengan memanfaatkan pencahayaan infrared (IR) dan pengolahan citra digital.

Sistem ini mengintegrasikan 15 LED infrared berukuran 5 mm sebagai sumber pencahayaan, ESP32-CAM dengan kamera OV2640 untuk akuisisi citra, serta metode Contrast Limited Adaptive Histogram Equalization (CLAHE) untuk meningkatkan kontras citra.

ESP32-CAM juga digunakan sebagai access point Wi-Fi sehingga hasil akuisisi citra dapat ditampilkan melalui antarmuka web dan diakses menggunakan browser pada laptop maupun smartphone.

Proyek ini berfokus pada perancangan, implementasi, integrasi, dan evaluasi awal prototipe Portable Vein Finder.

## 2. Tujuan Pengembangan

Tujuan pengembangan perangkat ini meliputi:

- Merancang dan mengimplementasikan prototipe Portable Vein Finder.
- Mengintegrasikan pencahayaan infrared menggunakan 15 LED IR.
- Mengimplementasikan ESP32-CAM sebagai perangkat akuisisi citra.
- Mengembangkan sistem transmisi citra melalui jaringan Wi-Fi.
- Menerapkan metode CLAHE untuk peningkatan kontras citra.
- Mengevaluasi kinerja perangkat berdasarkan aspek catu daya, pencahayaan, pengolahan citra, konektivitas, dan ketahanan baterai.

## 3. Spesifikasi Sistem

### A. Perangkat Keras

| Komponen | Spesifikasi |
|---|---|
| Mikrokontroler | ESP32-CAM |
| Modul kamera | OV2640 |
| Pencahayaan | 15 LED IR 5 mm |
| Resistor | 15 resistor 120 Ω |
| Baterai | 2 × Li-ion 18650 paralel |
| Modul pengisian daya | TP4056 |
| Konverter tegangan | MT3608 (Step-up 5 V) |
| Saklar | Saklar geser ON/OFF |

### B. Perangkat Lunak

- Arduino IDE / PlatformIO untuk pengembangan firmware.
- Google Colab untuk pengolahan dan analisis citra.
- OpenCV untuk pengolahan citra digital.
- CLAHE untuk peningkatan kontras citra.
- Antarmuka web untuk menampilkan hasil akuisisi kamera.

## 4. Arsitektur dan Alur Kerja Sistem

Sistem Portable Vein Finder terdiri atas tiga bagian utama:

**1. Sistem Pencahayaan dan Akuisisi Citra**

Susunan 15 LED infrared digunakan sebagai sumber pencahayaan, sedangkan ESP32-CAM dengan kamera OV2640 berfungsi untuk menangkap citra objek.

**2. Sistem Komunikasi**

ESP32-CAM dikonfigurasi sebagai access point Wi-Fi. Citra yang diperoleh kamera dapat diakses melalui alamat IP menggunakan browser pada laptop atau smartphone.

**3. Sistem Pengolahan Citra**

Citra hasil akuisisi diolah menggunakan metode CLAHE untuk meningkatkan kontras lokal. Hasil pengolahan kemudian dibandingkan dengan citra asli (RAW).

### Alur Kerja

1. Mengaktifkan sistem catu daya.
2. Mengaktifkan susunan LED infrared.
3. Melakukan akuisisi citra menggunakan ESP32-CAM.
4. Mengirimkan dan menampilkan citra melalui jaringan Wi-Fi.
5. Mengolah citra menggunakan metode CLAHE.
6. Membandingkan citra RAW dan hasil CLAHE.
7. Melakukan evaluasi berdasarkan parameter pengujian.

## 5. Hasil Implementasi dan Pengujian

Pengujian dilakukan untuk mengevaluasi kinerja awal prototipe Portable Vein Finder melalui beberapa parameter.

### 5.1 Pengujian Catu Daya

Pengujian dilakukan dengan mengukur tegangan keluaran modul MT3608 menggunakan multimeter digital pada kondisi tanpa beban dan saat beban aktif.

| Pengujian | Tanpa Beban | Beban Aktif |
|---|---:|---:|
| Uji 1 | 5,6 V | 4,6 V |
| Uji 2 | 5,1 V | 4,4 V |
| Rata-rata | 5,35 V | 4,50 V |

Hasil pengujian menunjukkan adanya perubahan tegangan keluaran antara kondisi tanpa beban dan beban aktif. Rata-rata tegangan keluaran saat beban aktif sebesar 4,50 V.

### 5.2 Pengujian Fungsi LED Infrared

Pengujian dilakukan terhadap 15 LED IR 5 mm melalui pengamatan visual terhadap indikasi cahaya merah samar pada masing-masing LED.

| Jarak Pengamatan | Rata-rata LED Teramati | Persentase |
|---|---:|---:|
| 5 cm | 13,8 | 92% |
| 10 cm | 13,8 | 92% |
| 15 cm | 12,8 | 85,3% |

Hasil menunjukkan bahwa sebagian besar LED memperlihatkan indikasi cahaya merah samar pada seluruh variasi jarak pengamatan.

### 5.3 Pengolahan Citra RAW dan CLAHE

Pengolahan citra dilakukan menggunakan Google Colab dengan metode Contrast Limited Adaptive Histogram Equalization (CLAHE).

Sebanyak delapan citra hasil akuisisi dikelompokkan berdasarkan variasi jarak, kemudian dianalisis menggunakan nilai indeks kontras global sebelum dan sesudah penerapan CLAHE.

| Jarak | n | RAW (Mean ± SD) | CLAHE (Mean ± SD) | DELTA (Mean ± SD) |
|---|---:|---:|---:|---:|
| 5 cm | 3 | 36,66 ± 2,39 | 42,85 ± 1,02 | 6,20 ± 2,91 |
| 10 cm | 2 | 20,87 ± 0,95 | 33,72 ± 2,29 | 12,85 ± 1,34 |
| 15 cm | 3 | 43,72 ± 43,88 | 53,41 ± 32,33 | 9,69 ± 11,76 |

Hasil menunjukkan bahwa nilai indeks kontras global meningkat setelah penerapan CLAHE pada ketiga variasi jarak. Peningkatan terbesar diperoleh pada jarak 10 cm dengan nilai DELTA sebesar 12,85.

### 5.4 Pengujian Konektivitas Wi-Fi dan Waktu Respons

Pengujian dilakukan dengan mengukur waktu yang diperlukan hingga citra dapat ditampilkan melalui antarmuka web pada beberapa variasi jarak.

| Jarak | Rata-rata Delay | Pengujian ≤ 5 Detik |
|---|---:|---:|
| 1 m | 1,96 detik | 5/5 |
| 2 m | 2,44 detik | 5/5 |
| 3 m | 4,40 detik | 4/5 |

Dari keseluruhan 15 pengujian, sebanyak 14 pengujian memenuhi target waktu respons maksimal 5 detik. Hasil menunjukkan bahwa rata-rata waktu respons meningkat seiring bertambahnya jarak perangkat terhadap ESP32-CAM.

### 5.5 Pengujian Ketahanan Baterai

Pengujian dilakukan menggunakan dua baterai Li-ion 18650 yang disusun paralel dengan mengoperasikan 15 LED IR dan ESP32-CAM secara bersamaan.

| Pengujian | Durasi Operasi |
|---|---|
| Uji 1 | 4 jam 55 menit |
| Uji 2 | 5 jam 5 menit |
| Rata-rata | 5 jam |

Hasil pengujian menunjukkan rata-rata durasi operasi sekitar 5 jam. Selama pengoperasian, pencahayaan LED IR cenderung berkurang ketika kapasitas baterai mendekati batas akhir operasi.

## 6. Dokumentasi dan Analisis

Dokumentasi proyek mencakup:

- Foto prototipe dan integrasi perangkat keras.
- Dokumentasi rangkaian catu daya dan pencahayaan IR.
- Hasil akuisisi citra menggunakan ESP32-CAM.
- Perbandingan citra RAW dan CLAHE.
- Grafik hasil pengujian setiap parameter.
- Dokumentasi pengujian konektivitas dan ketahanan baterai.

Data pengujian disimpan dalam bentuk tabel, grafik, dan dokumentasi pendukung agar proses evaluasi dapat ditelusuri kembali.

## 7. Keterbatasan dan Pengembangan Selanjutnya

Pengembangan selanjutnya difokuskan pada:

- Optimalisasi kestabilan tegangan catu daya saat beban aktif.
- Evaluasi pemerataan pencahayaan infrared.
- Optimalisasi kualitas akuisisi citra.
- Penyempurnaan parameter CLAHE.
- Evaluasi kinerja sistem pada variasi jarak, sudut, dan kondisi pencahayaan.
- Pengembangan desain perangkat agar lebih ringkas dan portabel.

Prototipe ini masih berada pada tahap penelitian dan pengembangan awal sehingga diperlukan pengujian dan validasi lebih lanjut sebelum dapat dipertimbangkan untuk penggunaan klinis.

## 8. Struktur Repository

Struktur direktori proyek dijelaskan pada bagian berikut.

## 9. Tim Pengembang

**Tim Portable Vein Finder – Perancangan Sistem Biomedis II**

1. Izzatul Jannah
2. Fitriah Ramadhani Aulia Rasyidin
3. Riya Dwi Sioni

## 10. Pernyataan Penggunaan

Portable Vein Finder merupakan prototipe penelitian dan pengembangan yang ditujukan untuk mendukung eksplorasi teknologi visualisasi pembuluh darah. Perangkat ini bukan alat diagnosis medis dan tidak dimaksudkan untuk menggantikan pemeriksaan klinis.

---

**Nama Proyek:** Portable Vein Finder  
**Platform:** ESP32-CAM  
**Kamera:** OV2640  
**Pencahayaan:** Infrared (IR)  
**Pengolahan Citra:** CLAHE  
**Komunikasi:** Wi-Fi  
**Status:** Pengembangan dan Evaluasi Awal Prototipe
