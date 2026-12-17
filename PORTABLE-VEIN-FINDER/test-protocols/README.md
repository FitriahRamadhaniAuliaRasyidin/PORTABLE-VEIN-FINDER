# Protokol pengujian

Setiap pengujian harus dilakukan dengan kondisi yang dicatat (tanggal, operator, konfigurasi perangkat, alat ukur, lingkungan, dan nomor ulangan). Pisahkan data aktual dari target/rencana.

## 1. Catu daya

1. Pastikan polaritas dan kondisi sambungan.
2. Ukur keluaran MT3608 dengan multimeter pada kondisi tanpa beban.
3. Aktifkan 15 LED IR dan ESP32-CAM, kemudian ukur kembali tegangan pada titik keluaran.
4. Catat tegangan dan, bila alat tersedia, arus beban. Lakukan minimal tiga ulangan untuk pengujian berikutnya.

## 2. Pemeriksaan LED IR

1. Aktifkan susunan 15 LED.
2. Pemeriksaan langsung dengan mata hanya mencatat indikasi cahaya merah samar yang mungkin tampak pada LED; hal ini bukan pengukuran radiasi NIR.
3. Untuk verifikasi emisi IR, gunakan detektor IR atau kamera dengan respons spektral yang telah dikonfirmasi.
4. Periksa resistor 120 Ω dan kondisi sambungan saat rangkaian tidak diberi daya.
5. Definisikan jarak pengamatan dari titik acuan yang konsisten. Jangan mencampur jarak pengamat-ke-LED dengan jarak LED-ke-kulit.

## 3. Akuisisi citra dan CLAHE

1. Tetapkan kamera, resolusi, fokus, eksposur, jarak, sudut, dan pencahayaan ruangan.
2. Ambil citra RAW pada setiap kondisi dengan nama file dan metadata konsisten.
3. Terapkan CLAHE menggunakan parameter yang dicatat.
4. Simpan citra sebelum/sesudah, parameter, dan metrik.
5. Pisahkan indeks kontras global dari penilaian visual keterlihatan vena; peningkatan simpangan baku intensitas tidak sendiri membuktikan deteksi vena yang benar.

## 4. Wi-Fi dan delay

1. Aktifkan access point ESP32-CAM.
2. Hubungkan satu perangkat klien ke AP.
3. Catat waktu dari permintaan/akses hingga citra tampil; definisi titik awal dan akhir harus sama pada semua ulangan.
4. Ulangi pada setiap jarak dengan lima ulangan atau lebih. Catat kegagalan/timeout.

## 5. Ketahanan baterai

1. Mulai dari kondisi baterai penuh dan catat tegangan awal.
2. Operasikan LED dan kamera bersama-sama.
3. Catat waktu mulai, perubahan tegangan, kondisi pencahayaan, dan waktu berhenti.
4. Definisikan kriteria akhir uji (misalnya kamera terputus atau tegangan turun ke batas yang ditetapkan). Jangan hanya mencatat durasi tanpa kondisi akhir.
