# Catatan dan isi repo

## Catatan

- Alatnya banyak? Pasang rilis percobaan di satu alat dulu lewat USB. Kalau sudah yakin, baru jadikan rilis resmi.
- Format tag harus `v1.2`: huruf v, angka, titik, angka.
- Alat hanya memasang versi yang **lebih baru**. Untuk membatalkan sebuah versi, buat tag baru dengan nomor lebih tinggi.
- Di program utama selalu pakai `WiFi.begin()` kosong. Kalau diisi nama dan password yang salah, Wi-Fi yang tersimpan ikut tertimpa.
- Program baru yang tidak bisa tersambung ke Wi-Fi dalam 60 detik dibatalkan, dan alat kembali ke versi lama. Yang diperiksa cuma Wi-Fi, bukan fungsi lampunya.
- Program yang macet total baru kembali ke versi lama setelah alatnya dimatikan lalu dinyalakan.
- Kompilasi di laptop gagal karena `intelhex` tidak ada? Buka terminal PlatformIO, lalu jalankan `pip install intelhex`.
- ESP32-S3 dengan Serial Monitor kosong: tambahkan `build_flags = -DARDUINO_USB_CDC_ON_BOOT=1` di `platformio.ini`.
- Pakai Arduino IDE? `ota.h` dan `akar.h` bisa dipakai juga. Tulis sendiri `#define VERSI "v1.0"` di baris paling atas, sebelum `#include "ota.h"`, dan samakan dengan tag-nya.

Sudah diuji di M5StickS3 (ESP32-S3). Untuk ESP32 biasa baru diuji sampai kompilasi.

Ini kode untuk video episode 11 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE). Di video, contohnya lampu taman. Di sini kita mulai dari LED berkedip, supaya gampang dilihat.

## Isi repo

| File | Isinya |
|---|---|
| `tutorial/` | program untuk langkah 1, 3, dan 4 |
| `simpan_wifi/` | program kecil untuk menyimpan Wi-Fi, dipakai sekali |
| `src/main.cpp` | program utama, awalnya berisi contoh dari video |
| `src/ota.h` | mengecek, mengunduh, dan kembali ke versi lama |
| `src/akar.h` | sertifikat untuk memastikan servernya benar-benar GitHub |
| `versi.py` | mengisi nomor versi dari tag Git |
| `.github/workflows/rilis.yml` | membuat rilis setiap ada push tag |
