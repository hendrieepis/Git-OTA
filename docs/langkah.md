# Tutorial: dari LED berkedip sampai update lewat GitHub

Kita mulai dari program paling sederhana, lalu menambah satu hal di tiap langkah. Jangan lanjut sebelum langkah yang sekarang berhasil.

| Langkah | Yang dikerjakan | Lewat | Tandanya berhasil |
|---|---|---|---|
| 1 | LED berkedip | USB | LED berkedip lambat |
| 2 | Simpan Wi-Fi di alat | USB | muncul `Wi-Fi tersimpan` |
| 3 | LED berkedip dan Wi-Fi | USB | muncul `Wi-Fi tersambung` |
| 4 | Pasang program yang bisa update sendiri, `v1.0` | USB | muncul `v1.0: kedip` |
| 5 | Ubah jadi kedip cepat, `v1.1` | **GitHub** | LED berkedip cepat |
| 6 | Coba versi rusak, `v1.2` | **GitHub** | alat kembali ke `v1.1` |

## Langkah 0: buat salinan repo ini

Klik **Use this template**, lalu **Create a new repository**. Beri nama `lampu_taman` dan pilih **Public**, karena alat mengunduh tanpa token. Setelah itu:

```bash
gh repo clone lampu_taman
cd lampu_taman
```

Buka folder itu di VS Code. Di `platformio.ini`, sesuaikan `board` dengan board kalian.

Semua perintah di bawah dijalankan dari folder `lampu_taman`. Di Windows, pakai Git Bash atau PowerShell.

## Langkah 1: LED berkedip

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

## Langkah 2: simpan Wi-Fi di alat

Repo-nya publik, jadi password Wi-Fi tidak boleh ada di program utama. Kita simpan langsung di memori alat, cukup sekali.

1. Di folder `simpan_wifi`, salin `secrets.example.h` menjadi `secrets.h`, lalu isi nama dan password Wi-Fi.
2. Buka `simpan_wifi.ino` di Arduino IDE, lalu upload.
3. Buka Serial Monitor di 115200 dan tunggu tulisan `Wi-Fi tersimpan`. Belum muncul? Tekan tombol reset.

`secrets.h` sudah ada di `.gitignore`, jadi tidak ikut ter-commit. Mulai sekarang jangan pakai **Erase Flash**, karena Wi-Fi yang tersimpan ikut terhapus.

## Langkah 3: LED berkedip dan Wi-Fi

```bash
cp tutorial/2_wifi.cpp src/main.cpp
```

Upload lagi dari PlatformIO. Hasilnya:

```
Kedip, jeda 1000 ms, Wi-Fi tersambung
```

Perhatikan programnya: `WiFi.begin()` **kosong**, tanpa nama dan password. Alat memakai yang tersimpan di langkah 2.

## Langkah 4: program yang bisa update sendiri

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

## Langkah 5: update lewat GitHub

Mulai sekarang kabel USB cuma untuk listrik dan Serial Monitor. **Jangan klik Upload.**

1. Di `src/main.cpp`, ubah `#define JEDA 1000` menjadi `#define JEDA 200`.
2. Kirim sebagai versi baru:

        git commit -am "Kedip lebih cepat"
        git push
        git tag -a v1.1 -m "Kedip lebih cepat"
        git push origin v1.1

3. Buka tab **Actions** di GitHub dan tunggu sampai centang hijau, sekitar satu menit. GitHub sedang mengompilasi program kalian dan membuat rilis percobaan.
4. Jadikan rilis resmi:

        gh release edit v1.1 --prerelease=false --latest

5. Tunggu 1 sampai 3 menit, karena alamat `latest` di GitHub tidak langsung berubah. Lalu tekan tombol **reset** di alat. Hasilnya:

        Terbaru di GitHub: v1.1
        Versi baru: v1.1
        Terbaru di GitHub: v1.1
        v1.1: kedip, jeda 200 ms

Mengunduh dan memasangnya sekitar 15 sampai 30 detik. Tulisan `ESP-ROM` dan `load:` yang muncul sesudahnya wajar, itu alat sedang menyala ulang.

LED sekarang berkedip cepat, padahal kalian tidak mengklik Upload. Tanpa ditekan reset pun, alat mengecek sendiri tiap satu jam.

Masih muncul versi lama atau `tidak terjangkau`? Tunggu satu menit, lalu reset lagi. Ini sering terjadi, walaupun di browser versi barunya sudah kelihatan.

## Langkah 6: sengaja dirusak

Bagaimana kalau program barunya salah, padahal alatnya sudah di atas tiang? Kita coba.

1. Di `src/main.cpp`, matikan baris Wi-Fi: `// WiFi.begin();`
2. Kirim sebagai `v1.2` dengan cara yang sama seperti langkah 5, sampai jadi rilis resmi. Lalu tekan reset.
3. Alat memasang `v1.2`, lalu diam sekitar 60 detik karena tidak bisa tersambung ke Wi-Fi. Setelah itu alat menyala ulang sendiri dan kembali ke `v1.1`:

        Terbaru di GitHub: v1.2
        v1.1: kedip, jeda 200 ms

    `v1.2` tidak dipasang lagi, karena alat mencatat versi itu pernah dicoba.

4. Hidupkan lagi baris `WiFi.begin();`, lalu kirim sebagai `v1.3`. Alat memasangnya seperti biasa.

Selesai. Kalian sudah punya alat yang bisa diperbarui dari jauh.
