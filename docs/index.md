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

![Blok diagram cara kerjanya](gambar/alur.svg)

Di memori ESP32 ada dua tempat program. Versi baru ditulis di tempat yang kosong, versi lama tidak disentuh. Jadi kalau ada yang salah, masih ada jalan pulang.

Penasaran? Kita mulai dari LED berkedip dulu.

[Mulai: Yang disiapkan](persiapan.md){ .tombol }
