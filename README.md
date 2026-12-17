# PORTABLE VEIN FINDER

**Portable Vein Finder berbasis ESP32-CAM dengan Pencahayaan Infrared dan Peningkatan Kontras CLAHE**

## 1. Project Overview

Portable Vein Finder merupakan proyek pengembangan perangkat portabel untuk membantu visualisasi pembuluh darah melalui pemanfaatan pencahayaan infrared (IR) dan pengolahan citra digital.

Sistem ini mengintegrasikan susunan LED infrared 5 mm sebagai sumber pencahayaan, ESP32-CAM sebagai modul akuisisi citra, serta metode Contrast Limited Adaptive Histogram Equalization (CLAHE) untuk meningkatkan kontras citra.

Proyek ini dikembangkan sebagai bagian dari kegiatan perancangan dan evaluasi prototipe Portable Vein Finder.

## 2. Project Objectives

Tujuan pengembangan proyek ini meliputi:

- Merancang perangkat Portable Vein Finder dengan bentuk portabel.
- Mengimplementasikan LED infrared sebagai sumber pencahayaan.
- Mengintegrasikan ESP32-CAM untuk akuisisi dan transmisi citra.
- Menerapkan metode CLAHE untuk peningkatan kontras citra.
- Mengevaluasi kinerja awal perangkat berdasarkan aspek kelistrikan, pencahayaan, pengolahan citra, konektivitas, dan daya baterai.

## 3. System Architecture

Sistem Portable Vein Finder terdiri atas tiga bagian utama:

**A. Hardware**
- ESP32-CAM
- LED infrared 5 mm (15 unit)
- Rangkaian resistor pembatas arus
- Catu daya dan baterai
- Rangkaian pendukung perangkat

**B. Image Processing**
- Akuisisi citra menggunakan ESP32-CAM.
- Pengolahan citra menggunakan metode CLAHE.
- Evaluasi perubahan kontras citra sebelum dan sesudah pemrosesan.

**C. Connectivity**
- Komunikasi melalui Wi-Fi.
- Transmisi citra melalui antarmuka web.
- Pemantauan hasil akuisisi citra melalui browser.

## 4. Hardware Specifications

| Komponen | Spesifikasi |
|---|---|
| Mikrokontroler | ESP32-CAM |
| Sumber pencahayaan | 15 LED infrared 5 mm |
| Pembatas arus | Resistor |
| Pengolahan citra | CLAHE |
| Komunikasi | Wi-Fi |
| Sumber daya | Baterai |

## 5. Repository Structure

```text
PORTABLE-VEIN-FINDER/
│
├── hardware/
│   ├── BOM.csv
│   └── POWER_ARCHITECTURE.md
│
├── firmware/
│   └── esp32-cam/
│       ├── platformio.ini
│       └── src/
│
├── web-interface/
│   └── index.html
│
├── analysis/
│   ├── clahe_analysis.py
│   └── requirements.txt
│
├── data/
│   ├── raw/
│   └── processed/
│
├── test-protocols/
│
├── results/
│
└── docs/
    ├── JTSiskom_Manuscript_Draft.docx
    ├── references.bib
    └── SYSTEM_OVERVIEW.md
```

## 6. Testing and Evaluation

Pengujian prototipe meliputi:

1. Pengujian fungsi LED infrared 5 mm.
2. Pengujian dan evaluasi catu daya.
3. Pengamatan hasil akuisisi citra.
4. Evaluasi peningkatan kontras menggunakan CLAHE.
5. Pengujian komunikasi dan waktu respons Wi-Fi.
6. Pengujian durasi penggunaan baterai.

Hasil pengujian didokumentasikan pada direktori `results/`.

## 7. Image Processing

Metode Contrast Limited Adaptive Histogram Equalization (CLAHE) digunakan untuk meningkatkan kontras citra melalui pemerataan histogram secara adaptif pada area lokal.

Tahapan pengolahan meliputi:
- Input citra.
- Penerapan CLAHE.
- Perbandingan citra sebelum dan sesudah pemrosesan.
- Evaluasi perubahan karakteristik kontras.

## 8. Development Status

**Current Status: Prototype Development and Evaluation**

Proyek telah mencapai tahap perancangan prototipe, integrasi komponen, implementasi awal sistem akuisisi citra, serta evaluasi awal terhadap beberapa parameter kinerja.

Pengembangan selanjutnya difokuskan pada penyempurnaan perangkat keras, firmware, pengolahan citra, dan evaluasi sistem.

## 9. Contributors

**Development Team – Portable Vein Finder**

- Izzatul Jannah
- Fitriah Ramadhani Aulia Rasyidin
- Riya Dwi Sioni

## 10. Disclaimer

Portable Vein Finder merupakan prototipe penelitian dan pengembangan. Perangkat ini belum ditujukan sebagai alat diagnosis medis atau pengganti pemeriksaan klinis.

---

**Project:** Portable Vein Finder  
**Platform:** ESP32-CAM  
**Image Processing:** CLAHE  
**Communication:** Wi-Fi
