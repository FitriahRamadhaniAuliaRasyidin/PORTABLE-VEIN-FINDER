# Ikhtisar sistem

## Tujuan
Membangun prototipe portabel yang mengintegrasikan pencahayaan infrared, akuisisi citra ESP32-CAM/OV2640, streaming melalui Wi-Fi lokal, dan peningkatan kontras citra menggunakan CLAHE.

## Blok utama
- **Catu daya:** 2 × 18650 paralel, TP4056, saklar, MT3608 target 5 V.
- **Pencahayaan:** 15 LED IR 5 mm, masing-masing dengan resistor 120 Ω.
- **Akuisisi:** ESP32-CAM + OV2640.
- **Komunikasi:** access point lokal; citra ditampilkan melalui browser.
- **Pemrosesan citra:** CLAHE pada Google Colab.

## Batas klaim
Perangkat masih merupakan prototipe teknik. Dokumentasi yang tersedia belum membuktikan akurasi deteksi vena, validasi klinis, sensitivitas kamera pada panjang gelombang LED, atau keselamatan penggunaan klinis.
