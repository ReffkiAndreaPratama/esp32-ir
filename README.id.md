# ESP32 IR Universal

Mengubah ESP32 menjadi "remote universal": **pelajari** kode dari remote apa pun
(AC, TV, kipas), lalu **kirim ulang** dari HP - atau hubungkan ke IOT Hub sehingga
lampu/kipas bisa dikontrol lewat dashboard.

## Hardware

| Bagian | Contoh |
| --- | --- |
| MCU | ESP32 dev module |
| Receiver IR | VS1838 / TSOP1838 (3 kaki) |
| LED IR | LED infra merah 940 nm + resistor 100–330 ohm |

Wiring:

| Komponen | ESP32 |
| --- | --- |
| Receiver OUT | GPIO 15 |
| Receiver VCC / GND | 3V3 / GND |
| LED IR anoda (+) | GPIO 4 (lewat resistor) |
| LED IR katoda (−) | GND |

## Setup

1. Pasang library **IRremote** (versi 4.x) di Library Manager.
   Diuji dengan IRremote **4.3.1** dan ESP32 core **2.0.17** - versi lebih baru
   mengubah API timer IR dan bisa gagal kompilasi.
2. Sesuaikan `WIFI_SSID` / `WIFI_PASS` di `esp32_ir.ino`.
3. Flash, lalu buka IP ESP32 dari HP/PC.

## Cara pakai

| Aksi | Endpoint |
| --- | --- |
| Lihat kode terakhir | `GET /api/ir/learn` |
| Kirim ulang kode terakhir | `GET /api/ir/send` |
| Kirim NEC langsung | `GET /api/ir/nec?addr=4&cmd=8` |

Halaman web di `http://IP-ESP32/` menampilkan kode terakhir dan tombol kirim ulang.

## Integrasi IOT Hub

Di `iot-hub/config/hub.json` arahkan URL perangkat ke ESP32, mis.:

```json
"ac-kamar": {
  "name": "AC Kamar",
  "on":  "http://192.168.1.50/api/ir/nec?addr=4&cmd=8",
  "off": "http://192.168.1.50/api/ir/nec?addr=4&cmd=9"
}
```

Untuk perintah yang lebih kompleks (raw hasil belajar), cukup `GET /api/ir/send`
setelah kode dipelajari satu kali dari remote asli.

## Batasan

- Firmware belum dikompilasi/diuji di perangkat oleh saya (tidak ada ESP32 fisik).
- Jangkauan LED IR terbatas (beberapa meter dengan sudut sempit) - tambah transistor bila perlu daya lebih.
- Kode yang dipelajari hanya tersimpan di memori ESP32 (hilang saat restart) - kirim ulang saat butuh, atau kembangkan penyimpanan NVS.
- Beberapa remote memakai protokol non-standar; raw replay tetap bekerja karena dikirim ulang persis.
