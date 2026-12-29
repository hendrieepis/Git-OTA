# Lampunya di atas tiang, programnya salah. Harus naik lagi?

![Alat di atas tiang mengambil program baru dari GitHub, tanpa kabel](gambar/ota.png)

Lampu taman sudah terpasang di atas tiang. Besoknya ketahuan: siang hari lampunya malah menyala.

Perbaikannya cuma **satu angka**. Tapi kabel USB-nya satu meter, tiangnya empat meter. Lampunya ada sepuluh.

Bagaimana kalau kalian cukup `git push` dari meja, lalu alatnya mengambil sendiri program barunya?

## Kenapa ini menarik?

- **Tidak perlu tangga dan kabel lagi.** USB cuma dipakai sekali, waktu pertama memasang.
- **Tidak perlu punya server.** File programnya dititipkan di GitHub Releases.
- **Versi rusak dibatalkan sendiri.** Program baru tidak bisa tersambung ke Wi-Fi? Alatnya kembali ke versi lama.
- **Kalian tidak perlu ada di dekat alatnya.** Asal alatnya punya internet.

## Masalahnya: salah kirim, alatnya bisa hilang kontak

Mengirim program lewat Wi-Fi itu bagian gampangnya. Yang bikin deg-degan itu ini:

- Unduhannya putus di tengah jalan. Alatnya masih hidup?
- Program barunya ternyata salah, dan Wi-Fi-nya ikut mati. Bagaimana mengirim perbaikannya?
- Ada sepuluh alat. Yang mana sudah versi baru?

Kalau tiga hal ini tidak dipikirkan, ujung-ujungnya naik tangga juga.

## Cara yang biasa dipakai

| Cara | Bagusnya | Kurangnya |
|---|---|---|
| Kabel USB | paling sederhana | harus datang ke alatnya, satu per satu |
| ArduinoOTA | sudah ada di Arduino, tanpa internet | biasanya laptop harus satu jaringan dengan alat |
| Server sendiri | bebas diatur | servernya harus dibuat, dijaga, dan dibayar |
| Layanan IoT siap pakai | tampilannya sudah jadi | ikut aturan dan batas layanannya |

Alatnya cuma satu dan ada di meja? **Pakai kabel USB saja.** Cara di sini berguna kalau alatnya jauh atau banyak.

## Idenya: alat yang bertanya, bukan kita yang mengirim

```mermaid
flowchart TD
  A["Kalian push tag v1.1"] --> B["GitHub mengompilasi dan membuat rilis"]
  B --> C["Alat bertanya tiap satu jam"]
  C -->|ada yang baru| D["Unduh, pasang, menyala ulang"]
  D -->|Wi-Fi tersambung| E["Versi baru dipakai terus"]
  D -->|Wi-Fi gagal| F["Kembali ke versi lama"]
```

Di memori ESP32 ada dua tempat program. Versi baru ditulis di tempat yang kosong, versi lama tidak disentuh. Jadi kalau ada yang salah, masih ada jalan pulang.

Penasaran? Kita mulai dari LED berkedip dulu.

## Yang disiapkan

- Board ESP32 dan kabel USB
- VS Code dengan ekstensi PlatformIO, dan Arduino IDE (cuma untuk langkah 2)
- Git dan [GitHub CLI](https://cli.github.com) (`gh`), sudah `gh auth login`
- Wi-Fi 2,4 GHz. ESP32 biasa tidak bisa memakai 5 GHz.

Belum pernah pakai Git? Baca dulu [Git-Mudah-Panduan-Praktis](https://github.com/hendrieepis/Git-Mudah-Panduan-Praktis).

## Tutorial: dari LED berkedip sampai update lewat GitHub

Kita mulai dari program paling sederhana, lalu menambah satu hal di tiap langkah. Jangan lanjut sebelum langkah yang sekarang berhasil.

| Langkah | Yang dikerjakan | Lewat | Tandanya berhasil |
|---|---|---|---|
| 1 | LED berkedip | USB | LED berkedip lambat |
| 2 | Simpan Wi-Fi di alat | USB | muncul `Wi-Fi tersimpan` |
| 3 | LED berkedip dan Wi-Fi | USB | muncul `Wi-Fi tersambung` |
| 4 | Pasang program yang bisa update sendiri, `v1.0` | USB | muncul `v1.0: kedip` |
| 5 | Ubah jadi kedip cepat, `v1.1` | **GitHub** | LED berkedip cepat |
| 6 | Coba versi rusak, `v1.2` | **GitHub** | alat kembali ke `v1.1` |

### Langkah 0: buat salinan repo ini

Klik **Use this template**, lalu **Create a new repository**. Beri nama `lampu_taman` dan pilih **Public**, karena alat mengunduh tanpa token. Setelah itu:

```bash
gh repo clone lampu_taman
cd lampu_taman
```

Buka folder itu di VS Code. Di `platformio.ini`, sesuaikan `board` dengan board kalian.

Semua perintah di bawah dijalankan dari folder `lampu_taman`. Di Windows, pakai Git Bash atau PowerShell.

### Langkah 1: LED berkedip

Belum ada Wi-Fi dan belum ada GitHub. Kita pastikan dulu board dan kabelnya beres.

```bash
cp tutorial/1_kedip.cpp src/main.cpp
```

Klik **Upload** di PlatformIO, lalu buka **Serial Monitor**. Hasilnya:

```
Kedip, jeda 1000 ms
Kedip, jeda 1000 ms
```

LED-nya diam, tapi tulisannya muncul? Berarti pin-nya beda. Ganti angka di `#define LED 2`, di ketiga file dalam folder `tutorial`.

### Langkah 2: simpan Wi-Fi di alat

Repo-nya publik, jadi password Wi-Fi tidak boleh ada di program utama. Kita simpan langsung di memori alat, cukup sekali.

1. Di folder `simpan_wifi`, salin `secrets.example.h` menjadi `secrets.h`, lalu isi nama dan password Wi-Fi.
2. Buka `simpan_wifi.ino` di Arduino IDE, lalu upload.
3. Buka Serial Monitor di 115200 dan tunggu tulisan `Wi-Fi tersimpan`. Belum muncul? Tekan tombol reset.

`secrets.h` sudah ada di `.gitignore`, jadi tidak ikut ter-commit. Mulai sekarang jangan pakai **Erase Flash**, karena Wi-Fi yang tersimpan ikut terhapus.

### Langkah 3: LED berkedip dan Wi-Fi

```bash
cp tutorial/2_wifi.cpp src/main.cpp
```

Upload lagi dari PlatformIO. Hasilnya:

```
Kedip, jeda 1000 ms, Wi-Fi tersambung
```

Perhatikan programnya: `WiFi.begin()` **kosong**, tanpa nama dan password. Alat memakai yang tersimpan di langkah 2.

### Langkah 4: program yang bisa update sendiri

```bash
cp tutorial/3_ota.cpp src/main.cpp
```

Di `src/ota.h`, ganti `USERNAME` dengan username GitHub kalian. Kalau nama repo-nya bukan `lampu_taman`, ganti juga.

Tambahannya cuma tiga:

| Kode | Gunanya |
|---|---|
| `#include "ota.h"` | mengambil fungsi update |
| `sahkanFirmware(...)` | Wi-Fi tersambung berarti program baru dipakai terus. Kalau tidak, kembali ke versi lama |
| `cekUpdate()` | bertanya ke GitHub: ada versi yang lebih baru? |

Commit dan beri tag **sebelum** upload, karena nomor versi di alat diambil dari tag:

```bash
git add .
git commit -m "LED berkedip dan OTA"
git push
git tag -a v1.0 -m "Kedip lambat"
git push origin v1.0
```

Upload lewat USB. Ini upload USB yang terakhir. Hasilnya:

```
Terbaru di GitHub: tidak terjangkau
v1.0: kedip, jeda 1000 ms
```

`tidak terjangkau` di sini wajar, karena belum ada rilis resmi di repo kalian.

### Langkah 5: update lewat GitHub

Mulai sekarang kabel USB cuma untuk listrik dan Serial Monitor. **Jangan klik Upload.**

1. Di `src/main.cpp`, ubah `#define JEDA 1000` menjadi `#define JEDA 200`.
2. Kirim sebagai versi baru:

   ```bash
   git commit -am "Kedip lebih cepat"
   git push
   git tag -a v1.1 -m "Kedip lebih cepat"
   git push origin v1.1
   ```

3. Buka tab **Actions** di GitHub dan tunggu sampai centang hijau, sekitar satu menit. GitHub sedang mengompilasi program kalian dan membuat rilis percobaan.
4. Jadikan rilis resmi:

   ```bash
   gh release edit v1.1 --prerelease=false --latest
   ```

5. Tunggu 1 sampai 3 menit, karena alamat `latest` di GitHub tidak langsung berubah. Lalu tekan tombol **reset** di alat. Hasilnya:

   ```
   Terbaru di GitHub: v1.1
   Versi baru: v1.1
   Terbaru di GitHub: v1.1
   v1.1: kedip, jeda 200 ms
   ```

Mengunduh dan memasangnya sekitar 15 sampai 30 detik. Tulisan `ESP-ROM` dan `load:` yang muncul sesudahnya wajar, itu alat sedang menyala ulang.

LED sekarang berkedip cepat, padahal kalian tidak mengklik Upload. Tanpa ditekan reset pun, alat mengecek sendiri tiap satu jam.

Masih muncul versi lama atau `tidak terjangkau`? Tunggu satu menit, lalu reset lagi. Ini sering terjadi, walaupun di browser versi barunya sudah kelihatan.

### Langkah 6: sengaja dirusak

Bagaimana kalau program barunya salah, padahal alatnya sudah di atas tiang? Kita coba.

1. Di `src/main.cpp`, matikan baris Wi-Fi: `// WiFi.begin();`
2. Kirim sebagai `v1.2` dengan cara yang sama seperti langkah 5, sampai jadi rilis resmi. Lalu tekan reset.
3. Alat memasang `v1.2`, lalu diam sekitar 60 detik karena tidak bisa tersambung ke Wi-Fi. Setelah itu alat menyala ulang sendiri dan kembali ke `v1.1`:

   ```
   Terbaru di GitHub: v1.2
   v1.1: kedip, jeda 200 ms
   ```

   `v1.2` tidak dipasang lagi, karena alat mencatat versi itu pernah dicoba.
4. Hidupkan lagi baris `WiFi.begin();`, lalu kirim sebagai `v1.3`. Alat memasangnya seperti biasa.

Selesai. Kalian sudah punya alat yang bisa diperbarui dari jauh.

## Kenapa kodenya ditulis begitu?

Semuanya ada di `src/ota.h`. Empat bagian ini yang membuat alatnya aman:

| Kode | Kenapa perlu |
|---|---|
| `lebihBaru(baru, VERSI)` | tanpa ini, alat bisa memasang program yang sama berulang-ulang. Angkanya dibandingkan satu per satu, karena `v1.10` itu lebih baru dari `v1.9` |
| `koneksi.setCACert(AKAR)` | memastikan servernya benar-benar GitHub. Kalau tidak dicek, orang lain bisa menyamar dan mengirim program palsu |
| `verifyRollbackLater()` | supaya program baru tidak langsung dianggap berhasil. Kita yang memutuskan, setelah Wi-Fi tersambung |
| `catatan.putString("dicoba", baru)` | versi yang pernah gagal diingat. Tanpa ini, alat memasang versi rusak yang sama tiap jam |

## Tantangan: jadikan punya kalian

1. **Mudah: lebih sering bertanya.** Di `src/main.cpp`, ganti `3600000UL` (satu jam) menjadi `600000UL` (10 menit). Kirim sebagai `v1.4`, tanpa kabel USB. Setelah alatnya memperbarui diri, dia akan bertanya tiap 10 menit.
2. **Sedang: jadikan lampu taman.** Ganti kedipnya dengan lampu yang menyala jam 6 sore sampai jam 5 pagi. Keputusannya sudah ada dan sudah diuji di [unit-test-esp32](https://github.com/hendrieepis/unit-test-esp32).
3. **Sulit: periksa lebih dari Wi-Fi.** Sekarang program baru dianggap sehat kalau Wi-Fi tersambung. Bagaimana kalau sensornya yang tidak terbaca? Tambahkan syaratnya di `sahkanFirmware(...)`.

Berhasil? Ceritakan di [Issues](https://github.com/hendrieepis/Git-OTA/issues).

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
