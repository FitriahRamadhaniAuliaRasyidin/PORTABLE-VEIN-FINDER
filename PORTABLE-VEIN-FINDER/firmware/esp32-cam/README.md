# Firmware ESP32-CAM

Firmware contoh ini menyediakan access point Wi-Fi, halaman web, dan MJPEG stream dari sensor kamera. Firmware **tidak mengendalikan 15 LED IR melalui GPIO** karena pemetaan rangkaian kendali LED tidak tercantum dalam dokumen progres. LED diasumsikan memperoleh catu daya melalui rangkaian hardware terpisah.

## Persiapan

- Pastikan board adalah ESP32-CAM yang pin kameranya cocok dengan `src/camera_pins.h`. File tersebut sekarang memakai contoh AI Thinker.
- Pastikan kamera OV2640 kompatibel dan terpasang baik.
- Pastikan suplai tegangan stabil sesuai spesifikasi board.
- Gunakan ESP32 Arduino core yang menyediakan `esp_camera.h` dan `esp_http_server.h`.
- Salin `secrets.example.h` menjadi `src/secrets.h`, lalu ganti SSID/password. File `secrets.h` diabaikan oleh Git.

## Upload dengan PlatformIO

```bash
cd firmware/esp32-cam
pio run -t upload
pio device monitor
```

Hubungkan laptop/ponsel ke AP yang tampil di Serial Monitor, lalu buka alamat IP yang dicetak. Port stream adalah 81.

## Catatan IR

ESP32-CAM/OV2640 tidak otomatis merupakan kamera NIR. Status IR-cut filter dan respons sensor pada panjang gelombang LED harus diuji. Jangan menyimpulkan kamera mampu menangkap NIR hanya karena gambar tampak grayscale.
