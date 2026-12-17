# Portable Vein Finder

Proyek pengembangan prototipe **Portable Vein Finder berbasis ESP32-CAM dan pencahayaan infrared** untuk akuisisi citra area tangan, streaming melalui Wi-Fi lokal, dan peningkatan kontras citra menggunakan CLAHE. Repositori ini disusun dari UTS dan Progress Report Perancangan Sistem Biomedis II Kelas RB.

> **Status:** prototipe dan evaluasi teknis awal. Repositori ini bukan perangkat medis tervalidasi dan tidak boleh digunakan sebagai satu-satunya dasar keputusan klinis atau tindakan venipuncture.

## Fitur yang terdokumentasi

- Sumber daya portabel: 2 baterai Li-ion 18650 paralel, TP4056, saklar geser, dan MT3608 dengan target keluaran 5 V.
- Pencahayaan: 15 LED infrared 5 mm dengan 15 resistor pembatas 120 Ω.
- Akuisisi citra: ESP32-CAM dengan sensor OV2640.
- Konektivitas: access point Wi-Fi lokal dan antarmuka browser.
- Pengolahan citra: CLAHE menggunakan Google Colab / Python OpenCV.

## Struktur repositori

```text
PORTABLE-VEIN-FINDER/
├── README.md
├── hardware/                 # BOM dan catatan perakitan
├── firmware/esp32-cam/       # firmware streaming ESP32-CAM
├── web-interface/            # antarmuka web demonstrasi
├── analysis/                 # skrip analisis RAW vs CLAHE
├── data/raw/                 # tempat citra mentah (tidak disertakan)
├── data/processed/           # keluaran CLAHE (tidak disertakan)
├── test-protocols/           # prosedur uji
├── results/                  # ringkasan data yang tercantum di laporan
└── docs/                     # arsitektur, batasan, naskah, checklist submit
```

## Mulai menggunakan repositori

1. Baca `hardware/BOM.csv` dan `hardware/POWER_ARCHITECTURE.md`.
2. Cocokkan model board ESP32-CAM dan pin kamera sebelum mengunggah firmware. File `camera_pins.h` yang tersedia menggunakan **contoh pin AI Thinker ESP32-CAM**; jangan gunakan sebelum model fisik board diverifikasi.
3. Buka `firmware/esp32-cam` dengan PlatformIO atau salin kode ke Arduino IDE dengan ESP32 Arduino core dan library `esp32-camera`.
4. Ubah kredensial access point melalui `secrets.h` lokal (file ini diabaikan Git).
5. Setelah firmware berjalan, hubungkan laptop/ponsel ke AP perangkat dan buka alamat IP yang tercetak di Serial Monitor (umumnya `192.168.4.1`).
6. Simpan citra mentah ke `data/raw/<jarak>/` dan jalankan skrip analisis CLAHE sesuai `analysis/README.md`.

## Hasil ringkas dari Progress Report

| Parameter | Hasil yang tercatat |
|---|---|
| Keluaran catu daya | 5,35 V tanpa beban; 4,50 V saat beban aktif |
| Pengamatan LED visual | 13,8; 13,8; 12,8 titik LED dengan indikasi merah samar pada catatan jarak 5, 10, 15 cm |
| Indeks kontras global RAW → CLAHE | Naik pada kelompok 5, 10, dan 15 cm; Δ rerata 6,20; 12,85; 9,69 |
| Delay tampilan | 1,96 s (1 m); 2,44 s (2 m); 4,40 s (3 m) |
| Ketahanan baterai | Rerata 5 jam dari dua ulangan |

File CSV lengkap berada di folder `results/`. Data angka disalin dari Progress Report; jangan menambahkan data baru tanpa mencatat sumber dan prosedurnya.

## Catatan teknis penting

- Cahaya merah samar pada kemasan LED IR hanya merupakan indikasi visual awal; bukan pengukuran intensitas radiasi infrared. Gunakan detektor IR atau kamera yang respons spektralnya telah diverifikasi untuk validasi emisi NIR.
- Modul OV2640 pada ESP32-CAM belum otomatis dapat disebut kamera sensitif IR. Verifikasi tipe modul dan status IR-cut filter terlebih dahulu.
- Firmware tidak mengendalikan 15 LED melalui GPIO karena pemetaan pin/rangkaian kendali LED tidak dijelaskan di dokumen sumber. LED dianggap sebagai rangkaian pencahayaan terpisah yang diberi daya dari sistem.
- Pinout AI Thinker yang dicantumkan hanya template awal. Sesuaikan dengan board fisik.
- Jangan commit password Wi-Fi, token, citra orang yang dapat dikenali, atau data personal.
- Lihat `docs/PRE_SUBMISSION_CHECKLIST.md` untuk informasi yang harus dilengkapi sebelum artikel dikirim.

## Membuat repositori GitHub

Buat repositori baru bernama `PORTABLE-VEIN-FINDER` (disarankan **Private** sampai status HKI dan izin publikasi disepakati dengan pembimbing). Setelah mengekstrak ZIP, jalankan:

```bash
git init
git add .
git commit -m "Initial portable vein finder project repository"
git branch -M main
git remote add origin https://github.com/USERNAME/PORTABLE-VEIN-FINDER.git
git push -u origin main
```

Ganti `USERNAME` dengan nama akun GitHub kalian. Jangan membuat lisensi publik sebelum tim dan pembimbing menyetujui status HKI.
