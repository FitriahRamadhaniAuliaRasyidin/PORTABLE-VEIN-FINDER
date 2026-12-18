# PORTABLE VEIN FINDER

**Rancang Bangun Portable Vein Finder Berbasis ESP32-CAM dengan Teknologi Infrared (IR) untuk Visualisasi Pembuluh Darah**

---

## 1. Deskripsi Proyek

Portable Vein Finder merupakan proyek pengembangan perangkat portabel yang dirancang untuk mendukung proses visualisasi pembuluh darah dengan memanfaatkan pencahayaan infrared (IR) dan pengolahan citra digital.

Sistem ini mengintegrasikan 15 LED infrared berukuran 5 mm sebagai sumber pencahayaan, ESP32-CAM dengan kamera OV2640 untuk akuisisi citra, serta metode Contrast Limited Adaptive Histogram Equalization (CLAHE) untuk meningkatkan kontras citra.

ESP32-CAM dikonfigurasi sebagai access point Wi-Fi sehingga hasil akuisisi citra dapat ditampilkan melalui antarmuka web dan diakses menggunakan browser pada laptop maupun smartphone.

Proyek ini mencakup perancangan perangkat keras, integrasi sistem, akuisisi dan pengolahan citra, serta evaluasi awal kinerja prototipe.

## 2. Tujuan Pengembangan

Tujuan pengembangan perangkat meliputi:

- Merancang dan mengimplementasikan prototipe Portable Vein Finder.
- Mengintegrasikan 15 LED infrared sebagai sumber pencahayaan.
- Mengimplementasikan ESP32-CAM untuk akuisisi dan transmisi citra.
- Mengembangkan antarmuka web untuk menampilkan hasil akuisisi citra.
- Menerapkan metode CLAHE untuk peningkatan kontras citra.
- Mengevaluasi kinerja perangkat dari aspek catu daya, pencahayaan, pengolahan citra, konektivitas Wi-Fi, dan ketahanan baterai.

## 3. Spesifikasi Sistem

### A. Perangkat Keras

| Komponen | Spesifikasi |
|---|---|
| Mikrokontroler | ESP32-CAM |
| Modul kamera | OV2640 |
| Sumber pencahayaan | 15 LED IR 5 mm |
| Resistor pembatas arus | 15 × 120 Ω |
| Baterai | 2 × Li-ion 18650 paralel |
| Modul pengisian daya | TP4056 |
| Konverter tegangan | MT3608 (Step-up 5 V) |
| Saklar | Saklar geser ON/OFF |

### B. Perangkat Lunak

- Arduino IDE / PlatformIO untuk pengembangan firmware.
- Google Colab untuk pengolahan dan analisis citra.
- Python dan OpenCV untuk pengolahan citra digital.
- CLAHE untuk peningkatan kontras citra.
- Antarmuka web untuk menampilkan hasil akuisisi kamera melalui browser.

## 4. Arsitektur dan Alur Kerja Sistem

Sistem Portable Vein Finder terdiri atas tiga bagian utama.

**A. Sistem Catu Daya**

Sistem daya menggunakan dua baterai Li-ion 18650 yang disusun paralel, modul TP4056 sebagai pengisi daya, saklar geser ON/OFF, serta MT3608 sebagai konverter step-up dengan target keluaran 5 V.

**B. Sistem Pencahayaan dan Akuisisi Citra**

Sebanyak 15 LED infrared 5 mm dengan resistor pembatas arus 120 Ω digunakan sebagai sumber pencahayaan. ESP32-CAM dengan kamera OV2640 berfungsi untuk melakukan akuisisi citra pada area tangan.

**C. Sistem Komunikasi dan Pengolahan Citra**

ESP32-CAM dikonfigurasi sebagai access point Wi-Fi. Hasil akuisisi citra ditampilkan melalui antarmuka web dan dapat diakses menggunakan browser. Citra selanjutnya dapat diolah menggunakan CLAHE untuk peningkatan kontras.

### Alur Kerja Sistem

1. Mengaktifkan sistem catu daya.
2. Mengaktifkan susunan LED infrared.
3. Melakukan akuisisi citra menggunakan ESP32-CAM.
4. Mengirimkan dan menampilkan citra melalui jaringan Wi-Fi.
5. Mengolah citra menggunakan metode CLAHE.
6. Membandingkan citra RAW dengan hasil pengolahan CLAHE.
7. Melakukan evaluasi berdasarkan parameter pengujian.

## 5. Hasil Implementasi dan Pengujian

Evaluasi prototipe dilakukan melalui beberapa kegiatan pengujian untuk mengetahui karakteristik kinerja masing-masing bagian sistem.

### 5.1 Pengujian Catu Daya

Pengujian dilakukan dengan mengukur tegangan keluaran modul MT3608 menggunakan multimeter digital pada kondisi tanpa beban dan saat beban aktif.

| Pengujian | Tanpa Beban | Beban Aktif |
|---|---:|---:|
| Uji 1 | 5,6 V | 4,6 V |
| Uji 2 | 5,1 V | 4,4 V |
| Rata-rata | 5,35 V | 4,50 V |

Berdasarkan dua kali pengujian, diperoleh rata-rata tegangan keluaran sebesar 5,35 V tanpa beban dan 4,50 V saat beban aktif. Pengujian beban dilakukan ketika LED IR dan ESP32-CAM beroperasi secara bersamaan. Hasil ini memberikan gambaran mengenai perubahan tegangan keluaran pada kondisi pengoperasian sistem.

### 5.2 Pengujian Fungsi LED Infrared

Pengujian dilakukan terhadap susunan 15 LED IR 5 mm dengan mengamati indikasi cahaya merah samar pada masing-masing LED secara visual. Pemeriksaan juga mencakup kondisi resistor pembatas arus dan hasil pencahayaan dari susunan LED pada prototipe.

| Jarak Pengamatan | Ulangan 1–5 | Rata-rata | Persentase |
|---|---|---:|---:|
| 5 cm | 14; 14; 14; 13; 14 | 13,8 | 92% |
| 10 cm | 14; 14; 13; 14; 14 | 13,8 | 92% |
| 15 cm | 13; 13; 12; 13; 13 | 12,8 | 85,3% |

Hasil pengamatan menunjukkan rata-rata 13,8 LED dengan indikasi cahaya merah samar pada jarak 5 cm dan 10 cm, serta 12,8 LED pada jarak 15 cm. Perbedaan jumlah yang teramati berkaitan dengan penyebaran cahaya, di mana intensitas cahaya yang sampai pada posisi pengamatan berkurang seiring bertambahnya jarak. Pengamatan ini digunakan sebagai pemeriksaan awal fungsi pencahayaan LED IR.

### 5.3 Pengujian Akuisisi dan Pengolahan Citra RAW dan CLAHE

Akuisisi citra dilakukan menggunakan ESP32-CAM dengan kamera OV2640. Kamera dapat menangkap dan menampilkan citra melalui antarmuka web. Citra yang diperoleh kemudian dikelompokkan berdasarkan jarak pengambilan 5 cm, 10 cm, dan 15 cm.

Pengolahan citra dilakukan menggunakan metode Contrast Limited Adaptive Histogram Equalization (CLAHE) melalui Google Colab. Evaluasi dilakukan dengan menghitung mean intensity dan indeks kontras global, kemudian membandingkan citra RAW dengan hasil CLAHE menggunakan nilai DELTA.

Sebanyak delapan citra digunakan dalam analisis, dengan distribusi sampel pada setiap variasi jarak sebagai berikut:

| Jarak | Jumlah Citra (n) | RAW (Mean ± SD) | CLAHE (Mean ± SD) | DELTA (Mean ± SD) |
|---|---:|---:|---:|---:|
| 5 cm | 3 | 36,66 ± 2,39 | 42,85 ± 1,02 | 6,20 ± 2,91 |
| 10 cm | 2 | 20,87 ± 0,95 | 33,72 ± 2,29 | 12,85 ± 1,34 |
| 15 cm | 3 | 43,72 ± 43,88 | 53,41 ± 32,33 | 9,69 ± 11,76 |

Keterangan:
- n merupakan jumlah citra yang dianalisis pada setiap variasi jarak.
- RAW menunjukkan indeks kontras global citra sebelum pengolahan.
- CLAHE menunjukkan indeks kontras global setelah pengolahan.
- DELTA menunjukkan selisih nilai indeks kontras antara citra CLAHE dan RAW.
- SD merupakan simpangan baku dari hasil pengukuran.

Berdasarkan hasil pengolahan, nilai indeks kontras global meningkat setelah penerapan CLAHE pada ketiga variasi jarak. Peningkatan terbesar diperoleh pada jarak 10 cm dengan DELTA sebesar 12,85.

Pada jarak 15 cm, simpangan baku hasil pengolahan relatif lebih besar dibandingkan variasi jarak lainnya. Hal ini menunjukkan adanya variasi nilai indeks kontras yang lebih besar antarcitra pada kelompok tersebut, sehingga nilai rata-rata perlu diinterpretasikan bersama simpangan bakunya.

### 5.4 Pengujian Konektivitas Wi-Fi dan Waktu Respons

Pengujian konektivitas dilakukan dengan menghubungkan laptop atau smartphone ke jaringan Wi-Fi ESP32-CAM. Antarmuka kamera diakses melalui browser menggunakan alamat IP perangkat. Pengujian waktu respons dilakukan pada tiga variasi jarak dengan lima kali pengulangan pada setiap jarak.

| Jarak Pengujian | U1 | U2 | U3 | U4 | U5 | Rata-rata | Memenuhi ≤5 detik |
|---|---:|---:|---:|---:|---:|---:|---:|
| 1 m | 1,8 | 2,0 | 1,9 | 2,1 | 2,0 | 1,96 s | 5/5 |
| 2 m | 2,2 | 2,5 | 2,3 | 2,8 | 2,4 | 2,44 s | 5/5 |
| 3 m | 3,6 | 4,1 | 4,7 | 5,2 | 4,4 | 4,40 s | 4/5 |

Hasil pengujian menunjukkan bahwa rata-rata waktu respons meningkat seiring bertambahnya jarak pengujian terhadap ESP32-CAM. Pada jarak 1 meter diperoleh rata-rata 1,96 detik, sedangkan pada jarak 3 meter diperoleh rata-rata 4,40 detik. Secara keseluruhan, 14 dari 15 pengujian memenuhi target waktu respons maksimal 5 detik.

### 5.5 Pengujian Ketahanan Baterai

Pengujian ketahanan baterai dilakukan menggunakan dua baterai Li-ion 18650 yang disusun paralel. Pengujian dilaksanakan dengan mengaktifkan seluruh 15 LED IR dan ESP32-CAM secara bersamaan, kemudian mengoperasikan perangkat secara kontinu dan mencatat durasi penggunaan menggunakan stopwatch.

| Pengujian | Durasi |
|---|---|
| Uji 1 | 4 jam 55 menit |
| Uji 2 | 5 jam 5 menit |
| Rata-rata | 5 jam |

Berdasarkan dua kali pengujian, diperoleh rata-rata durasi operasi sekitar 5 jam. Selama pengoperasian, kecerahan LED IR cenderung berkurang ketika kapasitas baterai mendekati batas akhir operasi.

## 6. Dokumentasi dan Analisis

Dokumentasi proyek mencakup:

- Foto prototipe dan integrasi perangkat keras.
- Dokumentasi rangkaian catu daya dan susunan LED IR.
- Hasil akuisisi citra menggunakan ESP32-CAM.
- Perbandingan citra RAW dan hasil pengolahan CLAHE.
- Grafik pengujian tegangan catu daya.
- Grafik pengamatan fungsi LED IR.
- Grafik perbandingan indeks kontras RAW dan CLAHE.
- Grafik pengujian waktu respons Wi-Fi.
- Grafik ketahanan baterai.

Data pengujian disimpan dalam bentuk tabel, grafik, dan dokumentasi pendukung untuk memudahkan penelusuran hasil evaluasi.

## 7. Pengembangan Selanjutnya

Pengembangan perangkat selanjutnya difokuskan pada:

- Penyempurnaan sistem catu daya dan kestabilan tegangan.
- Evaluasi pemerataan pencahayaan infrared.
- Optimalisasi kualitas akuisisi citra.
- Penyempurnaan parameter pengolahan CLAHE.
- Evaluasi sistem pada variasi jarak, sudut, dan kondisi pencahayaan.
- Penyempurnaan desain perangkat agar lebih ringkas dan portabel.

## 8. Struktur Repositori

Repositori proyek disusun untuk mengelompokkan dokumentasi perangkat keras, firmware, antarmuka web, prosedur pengujian, hasil evaluasi, dan dokumen pendukung.

```text
PORTABLE-VEIN-FINDER/
│
├── analysis/
│   ├── Analisis_RAW_CLAHE_VeinFinder_BATCH_ZIP_HasilPSB2 (1).ipynb
│   ├── README.md
│   ├── clahe_analysis.py
│   └── requirements.txt
│
├── data/
│   ├── processed/
│   │   ├── jarak_5cm/
│   │   ├── jarak_10cm/
│   │   ├── jarak_15cm/
│   │   └── .gitkeep
│   │
│   └── raw/
│       ├── jarak_5cm/
│       ├── jarak_10cm/
│       └── jarak_15cm/
│
├── docs/
│   ├── BM 100 PSB finAL (1).docx
│   ├── BM 200 2026 Final.. (1).pdf
│   ├── BM 300 2026 final.. (1).pdf
│   ├── Draft Paten Proses fix.docx
│   ├── MANUSCRIPT_STATUS.txt
│   ├── Manuskrip_Portable_Vein_Finder_Medika_Teknika.docx
│   ├── PRE_SUBMISSION_CHECKLIST.md
│   ├── Proposal Riset PSB I Portable Vein Finder final.pdf
│   ├── SYSTEM_OVERVIEW.md
│   └── references.bib
│
├── firmware/
│   └── esp32-cam/
│       ├── src/
│       ├── README.md
│       ├── platformio.ini
│       └── secrets.example.h
│
├── hardware/
│   ├── BOM.csv
│   ├── Bagian dalam perangkat.jpeg
│   ├── POWER_ARCHITECTURE.md
│   └── prototipe_vein_finder.jpeg
│
├── results/
│   ├── README.md
│   ├── battery_runtime.csv
│   ├── clahe_summary.csv
│   ├── led_visual_observation.csv
│   ├── power_supply.csv
│   └── wifi_delay.csv
│
├── test-protocols/
│   └── README.md
│
├── web-interface/
│   ├── README.md
│   └── index.html
│
├── .gitignore
└── README.md
```

**Keterangan direktori:**

| Direktori | Isi dan Fungsi |
|---|---|
| `hardware/` | Daftar komponen, arsitektur catu daya, skematik, dan dokumentasi rangkaian. |
| `firmware/esp32-cam/` | Program dan konfigurasi ESP32-CAM. |
| `web-interface/` | Source code dan dokumentasi antarmuka web. |
| `analysis/` | Program dan kebutuhan pustaka untuk analisis citra RAW dan CLAHE. |
| `data/` | Penyimpanan citra mentah dan citra hasil pengolahan. |
| `test-protocols/` | Prosedur pelaksanaan setiap pengujian. |
| `results/` | Rekapitulasi data, tabel, dan hasil pengujian. |
| `docs/` | Laporan, manuskrip jurnal, diagram sistem, dan referensi. |

## 9. Tim Pengembang

**Tim Portable Vein Finder – Perancangan Sistem Biomedis II, Kelas RB**

1. Izzatul Jannah
2. Fitriah Ramadhani Aulia Rasyidin
3. Riya Dwi Sioni

## 10. Pernyataan Penggunaan

Portable Vein Finder merupakan prototipe penelitian dan pengembangan yang ditujukan untuk mendukung eksplorasi teknologi visualisasi pembuluh darah. Perangkat ini belum tervalidasi untuk penggunaan klinis dan tidak dimaksudkan sebagai pengganti pemeriksaan, diagnosis, maupun prosedur medis profesional.

---

**Nama Proyek:** Portable Vein Finder  
**Mikrokontroler:** ESP32-CAM  
**Kamera:** OV2640  
**Pencahayaan:** Infrared (IR)  
**Pengolahan Citra:** CLAHE  
**Komunikasi:** Wi-Fi  
**Status:** Pengembangan dan Evaluasi Awal Prototipe
