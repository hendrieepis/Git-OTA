# Update ESP32 lewat GitHub (OTA)

![Update ESP32 lewat GitHub (OTA)](docs/gambar/ota.png)

ESP32 mengecek GitHub tiap satu jam. Ada versi baru? Dia mengunduh dan memasangnya sendiri lewat Wi-Fi. Kalau versi barunya tidak bisa tersambung ke Wi-Fi, alat kembali ke versi lama.

**Tutorial lengkap: https://hendrieepis.github.io/Git-OTA/**

![Blok diagram cara kerja](docs/gambar/alur.svg)

## Cara singkat

1. Klik **Use this template**, buat repo publik bernama `lampu_taman`, lalu ganti `USERNAME` di `src/ota.h`.
2. Simpan Wi-Fi di alat dengan program di `simpan_wifi/`, sekali saja.
3. Beri tag `v1.0`, lalu upload lewat USB untuk yang terakhir kali.
4. Selanjutnya cukup push tag baru, lalu jadikan rilis resmi.

Baru pertama kali? Ikuti [langkah demi langkah](https://hendrieepis.github.io/Git-OTA/langkah/), mulai dari LED berkedip.

Video: episode 11 di playlist [belajar-github](https://www.youtube.com/playlist?list=PLVjcIQtGWufE).
