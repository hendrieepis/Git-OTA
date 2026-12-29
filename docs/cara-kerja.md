# Kenapa kodenya ditulis begitu?

Semuanya ada di `src/ota.h`. Empat bagian ini yang membuat alatnya aman:

| Kode | Kenapa perlu |
|---|---|
| `lebihBaru(baru, VERSI)` | tanpa ini, alat bisa memasang program yang sama berulang-ulang. Angkanya dibandingkan satu per satu, karena `v1.10` itu lebih baru dari `v1.9` |
| `koneksi.setCACert(AKAR)` | memastikan servernya benar-benar GitHub. Kalau tidak dicek, orang lain bisa menyamar dan mengirim program palsu |
| `verifyRollbackLater()` | supaya program baru tidak langsung dianggap berhasil. Kita yang memutuskan, setelah Wi-Fi tersambung |
| `catatan.putString("dicoba", baru)` | versi yang pernah gagal diingat. Tanpa ini, alat memasang versi rusak yang sama tiap jam |
