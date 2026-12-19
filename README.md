# N2 IOT — NodeMCU 1.0 / ESP-12E (ESP8266)

Firmware N2 IOT untuk ESP8266 NodeMCU 1.0 / ESP-12E dengan 4 relay, tombol melalui PCF8574, dashboard web, Blynk, timer, dan jadwal harian.

## Pinout

| Fungsi | NodeMCU | GPIO |
|---|---:|---:|
| Relay CH1 | D5 | 14 |
| Relay CH2 | D6 | 12 |
| Relay CH3 | D7 | 13 |
| Relay CH4 | D0 | 16 |
| PCF8574 SDA | D2 | 4 |
| PCF8574 SCL | D1 | 5 |
| Tombol CH1..4 | PCF8574 P0..P3 | I2C |

PCF8574 default address `0x20` (A0/A1/A2 ke GND). Supply module 3.3V; pastikan pull-up SDA/SCL ke 3.3V, bukan 5V. Tombol menghubungkan P0..P3 ke GND saat ditekan.

## Build otomatis dengan GitHub Actions

1. Buat repository GitHub baru lalu upload/push seluruh isi folder ini ke branch `main` (folder `.github/workflows` harus ikut).
2. Buka tab **Actions** pada repository.
3. Workflow **Build N2 IOT ESP8266** berjalan otomatis saat push, atau jalankan lewat **Run workflow**.
4. Setelah selesai, buka hasil workflow dan unduh artifact **N2_IOT-ESP8266-NodeMCU-1.0**.
5. Di dalam artifact terdapat file firmware `.bin` untuk NodeMCU 1.0 (ESP-12E).

Workflow memakai Arduino CLI, ESP8266 Arduino Core, dan library Blynk. Target board: `esp8266:esp8266:nodemcuv2`.

## Build lokal (opsional)

Pasang Arduino CLI, lalu jalankan:

```bash
arduino-cli core update-index --additional-urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli core install esp8266:esp8266 --additional-urls https://arduino.esp8266.com/stable/package_esp8266com_index.json
arduino-cli lib install Blynk
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 .
```

## Konfigurasi dan fitur

- AP konfigurasi: SSID `N2 IOT`, password `12345678`, dashboard `http://192.168.4.1`.
- Blynk relay V0–V3; virtual pin automasi V16–V19 dan timer command V4–V7 mengikuti implementasi firmware.
- Waktu NTP WIB (UTC+7).
- Penyimpanan menggunakan EEPROM emulation ESP8266.
- Relay default ACTIVE HIGH. Ubah `RELAY_ACTIVE_HIGH` di `src/config.h` jika modul relay aktif LOW.

## Peringatan hardware

GPIO ESP8266 hanya 3.3V. Pastikan input modul relay kompatibel dengan logika 3.3V. Jangan hubungkan sinyal 5V ke GPIO. PCF8574 dan pull-up I2C harus menggunakan 3.3V.
