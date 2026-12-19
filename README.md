# N2 IOT — ESP8266 NodeMCU

Firmware N2 IOT untuk ESP8266 NodeMCU (ESP-12E/ESP-12F), dengan 4 relay, tombol melalui PCF8574, dashboard web lokal, Blynk, timer, dan jadwal harian.

## Mapping hardware

| Fungsi | NodeMCU | GPIO / pin IC |
|---|---:|---:|
| Relay CH1 | D5 | GPIO14 |
| Relay CH2 | D6 | GPIO12 |
| Relay CH3 | D7 | GPIO13 |
| Relay CH4 | D0 | GPIO16 |
| PCF8574 SDA | D2 | GPIO4 |
| PCF8574 SCL | D1 | GPIO5 |
| Tombol CH1–CH4 | — | P0–P3 |

PCF8574 default `0x20`; hubungkan A0/A1/A2 ke GND. Beri PCF8574 supply 3.3V dan pastikan pull-up SDA/SCL tidak menuju 5V. Tombol menghubungkan P0–P3 ke GND saat ditekan.

## Build otomatis GitHub Actions

Workflow memasang ESP8266 Arduino core dan library Blynk, lalu compile untuk `esp8266:esp8266:nodemcuv2`. Hasil build tersedia sebagai artifact `N2_IOT-firmware`.

## Library
- ESP8266 Arduino core oleh ESP8266 Community
- Blynk library
- `ESP8266WiFi`, `ESP8266WebServer`, `EEPROM`, `Wire`, dan `time` dari ESP8266 core

## Akses dan konfigurasi
- Access Point: SSID `N2 IOT`, password `12345678`, dashboard `http://192.168.4.1`.
- Masukkan SSID/password Wi-Fi dan Auth Token Blynk melalui dashboard.
- Blynk V0–V3 mengendalikan CH1–CH4; V4–V7 timer; V8–V19 jadwal dan status.
- Zona waktu WIB (UTC+7), sinkronisasi waktu melalui NTP.

## Catatan
- Penyimpanan konfigurasi menggunakan EEPROM emulation ESP8266.
- Relay dikonfigurasi ACTIVE HIGH (HIGH=ON). Jika modul relay kamu aktif LOW, ubah `RELAY_ACTIVE_HIGH` menjadi `false` di `src/config.h`.
- PCF8574 dibaca melalui I2C; tombol aktif LOW dan debounce 50 ms.
- Timer yang sedang berjalan akan dimulai ulang dengan durasi tersimpan setelah perangkat reboot; timer tidak memakai RTC.
- Gunakan catu daya stabil dan pastikan modul relay, beban, isolasi, serta pengawatan sesuai spesifikasi.
