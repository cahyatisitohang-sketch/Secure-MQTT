# P6 IoT – Mengamankan Komunikasi MQTT

## Deskripsi Proyek
Proyek ini merupakan implementasi komunikasi MQTT menggunakan ESP32, sensor suara KY-037, dan LED Matrix MAX7219 dengan broker Mosquitto lokal.

Proyek dikembangkan untuk menerapkan keamanan komunikasi MQTT menggunakan autentikasi username dan password serta menonaktifkan akses anonim.

## Perangkat dan Teknologi
- ESP32 DOIT DevKit V1
- Sensor suara KY-037
- LED Matrix MAX7219
- Mosquitto MQTT Broker
- PlatformIO
- MQTT.js
- HTML, CSS, dan JavaScript

## Fitur
1. ESP32 mendeteksi suara melalui sensor KY-037.
2. ESP32 mengirimkan data suara ke broker MQTT.
3. Dashboard web menerima data suara secara real-time.
4. Dashboard mengirim perintah STAR, LOVE, dan OFF.
5. ESP32 menampilkan pola LED sesuai perintah.
6. Broker Mosquitto menggunakan autentikasi username dan password.
7. Koneksi anonim dinonaktifkan.

## MQTT Configuration

| Parameter | Keterangan |
|---|---|
| Broker | Mosquitto lokal |
| Port MQTT | 1883 |
| Port WebSocket | 9001 |
| Autentikasi | Username dan password |
| Anonymous Access | Disabled |

## MQTT Topics

- Publish: `polibatam/if316/3312501031-3312501040/suara`
- Subscribe: `polibatam/if316/3312501031-3312501040/led`

## Pengujian Keamanan
1. Menguji koneksi tanpa autentikasi dan memastikan broker menolak koneksi.
2. Menguji koneksi menggunakan username dan password yang benar.
3. Menguji pengiriman dan penerimaan pesan MQTT.

## Cara Menjalankan
1. Instal Visual Studio Code dan PlatformIO.
2. Instal Mosquitto MQTT Broker.
3. Salin `include/secrets.example.h` menjadi `include/secrets.h`.
4. Salin `secrets.example.js` menjadi `secrets.js`.
5. Isi konfigurasi lokal dengan kredensial masing-masing.
6. Jalankan broker Mosquitto.
7. Build dan upload program ke ESP32.
8. Jalankan dashboard web.

## Nama & NIM
- Cahyati Lamona Sitohang - 3312501040


## Catatan Keamanan
File konfigurasi yang berisi username, password, dan informasi jaringan pribadi tidak disertakan dalam repository publik. Gunakan file konfigurasi contoh untuk pengembangan.