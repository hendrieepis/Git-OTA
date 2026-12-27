# Update ESP32 lewat GitHub (OTA)

Kode untuk video episode 11 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE). Alat mengecek rilis terbaru tiap satu jam. Kalau ada versi yang lebih baru, alat mengunduh, memasang, lalu menyala ulang.

## Mulai

Klik **Use this template**, lalu **Create a new repository**. Beri nama `lampu_taman` dan pilih **Public**, karena alat mengunduh tanpa token. Setelah itu clone repo milik kalian sendiri.

| File | Isinya |
|---|---|
| `simpan_wifi/` | program kecil untuk menyimpan Wi-Fi, dipakai sekali |
| `src/main.cpp` | program utama |
| `src/ota.h` | mengecek, mengunduh, dan kembali ke versi lama |
| `src/akar.h` | sertifikat untuk memastikan servernya benar-benar GitHub |
| `versi.py` | mengisi nomor versi dari tag Git |
| `.github/workflows/rilis.yml` | membuat rilis setiap ada push tag |

## Cara pakai

1. **Simpan Wi-Fi di alat, sekali saja.** Di folder `simpan_wifi`, salin `secrets.example.h` menjadi `secrets.h`, isi nama dan password Wi-Fi, lalu upload lewat USB. Tunggu tulisan `Wi-Fi tersimpan` di Serial Monitor. File `secrets.h` jangan di-commit.
2. **Ganti alamatnya.** Di `src/ota.h`, ganti `USERNAME` dengan username kalian. Kalau nama repo-nya bukan `lampu_taman`, ganti juga. Sesuaikan `board` di `platformio.ini` dengan board kalian.
3. **Pasang versi pertama.** Commit, push, lalu buat tag:

   ```bash
   git tag -a v1.0 -m "Versi awal"
   git push origin v1.0
   ```

   Setelah itu upload lewat USB dengan PlatformIO. Jangan hapus seluruh memori (Erase Flash), karena Wi-Fi yang tersimpan ikut hilang.
4. **Buat versi baru.** Ubah kode, commit, push, lalu push tag `v1.1`. GitHub membuat rilis percobaan.
5. **Coba di satu alat, lalu jadikan resmi:**

   ```bash
   gh release edit v1.1 --prerelease=false --latest
   ```

   Alamat `latest` di GitHub baru berubah sekitar 1 sampai 3 menit kemudian. Tekan reset kalau mau alat langsung mengecek.

## Catatan

- Panduan dasar Git: [Git-Mudah-Panduan-Praktis](https://github.com/hendrieepis/Git-Mudah-Panduan-Praktis)
- Format tag harus `v1.2`: huruf v, angka, titik, angka.
- Alat hanya memasang versi yang **lebih baru**. Untuk membatalkan sebuah versi, buat tag baru dengan nomor lebih tinggi.
- Di program utama selalu pakai `WiFi.begin()` kosong. Kalau diisi nama dan password yang salah, Wi-Fi yang tersimpan ikut tertimpa.
- Program baru yang tidak bisa tersambung ke Wi-Fi dalam 60 detik dibatalkan, dan alat kembali ke versi lama. Yang diperiksa cuma Wi-Fi, bukan fungsi lampunya.
- Program yang macet total baru kembali ke versi lama setelah alatnya dimatikan lalu dinyalakan.
- ESP32-S3 dengan Serial Monitor kosong: tambahkan `build_flags = -DARDUINO_USB_CDC_ON_BOOT=1` di `platformio.ini`.
- Pakai Arduino IDE? `ota.h` dan `akar.h` bisa dipakai juga. Tulis sendiri `#define VERSI "v1.0"` di baris paling atas, sebelum `#include "ota.h"`, dan samakan dengan tag-nya.

Sudah diuji di M5StickS3 (ESP32-S3). Untuk ESP32 biasa baru diuji sampai kompilasi.
