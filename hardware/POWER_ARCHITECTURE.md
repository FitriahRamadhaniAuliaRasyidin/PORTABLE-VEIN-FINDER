# Arsitektur catu daya dan integrasi

Skema tingkat sistem yang tercatat pada dokumen: **2 × 18650 paralel → TP4056 → saklar geser → MT3608 (target 5 V)**. Sistem mengoperasikan cabang pencahayaan 15 LED IR + 15 resistor 120 Ω dan ESP32-CAM/OV2640. Diagram pada dokumen ini merupakan arsitektur fungsional, bukan pengganti skema rangkaian/pinout.

## Pemeriksaan sebelum perakitan

- Pastikan polaritas baterai, TP4056, MT3608, dan saklar benar.
- Cocokkan arus total cabang LED dan ESP32-CAM dengan kemampuan baterai, modul charger, konverter, dan kabel.
- Atur keluaran MT3608 dengan multimeter sebelum memasang beban.
- Hasil laporan menunjukkan 5,35 V tanpa beban dan 4,50 V saat beban aktif. Periksa ulang tegangan dan arus dengan pengukuran berulang sebelum operasi panjang.
- Nilai resistor 120 Ω adalah nilai dari rancangan UTS; periksa ulang arus LED menggunakan tegangan maju dan spesifikasi LED aktual sebelum mengubah rangkaian.

**Belum tersedia dalam sumber:** diagram skematik lengkap, pembagian jalur 5 V/3,3 V, ukuran kabel, koneksi pin kamera, dan pemetaan pin GPIO. Jangan mengarang koneksi; tambahkan diagram final dari file rancangan BM100/BM200/BM300 setelah diverifikasi.
