# IoT-Based Fertilizer Sprinkler System

Sistem penyiraman pupuk otomatis berbasis IoT menggunakan ESP8266 NodeMCU dengan monitoring real-time melalui Firebase.

## Deskripsi Proyek

Proyek ini adalah sistem otomasi penyiraman pupuk yang dapat dikontrol dan dimonitor secara remote melalui Firebase Realtime Database. Sistem dilengkapi dengan sensor level cairan untuk memantau jumlah pupuk yang tersedia.

## Fitur

- **Kontrol Remote**: Kontrol pompa pupuk dari mana saja melalui Firebase
- **Monitoring Real-time**: Pantau level pupuk secara real-time (Full, Sedang, Hampir Habis, Habis)
- **Penjadwalan Otomatis**: Dukungan untuk penyiraman otomatis berdasarkan waktu
- **Integrasi Aplikasi**: Siap diintegrasikan dengan aplikasi Android
- **Status Pupuk**: Notifikasi otomatis status level pupuk ke database

## Hardware yang Dibutuhkan

- ESP8266 NodeMCU (ESP-12E Module)
- Relay Module 1 Channel
- Water Pump / Pompa Air
- 3x Sensor Level Air / Float Switch
- Power Supply 5V
- Kabel Jumper
- Selang Air

## Pin Configuration

| Pin | Fungsi |
|-----|--------|
| D0  | Sensor Full |
| D1  | Sensor Sedang |
| D2  | Sensor Habis |
| D3  | Relay Pompa |

## Library yang Dibutuhkan

Library berikut sudah disertakan dalam folder `Library/`:

- ESP8266WiFi
- FirebaseESP8266
- NTPClient
- ArduinoJson
- Adafruit_BusIO
- ArduinoHttpClient
- WiFi101

### Cara Install Library

1. Copy semua folder yang ada di dalam `Library/`
2. Paste ke `Documents/Arduino/libraries/`
3. Restart Arduino IDE

## Cara Penggunaan

### 1. Setup Arduino IDE

1. Buka Arduino IDE
2. File → Preferences
3. Tambahkan URL berikut di "Additional Boards Manager URLs":
   ```
   http://arduino.esp8266.com/stable/package_esp8266com_index.json
   ```
4. Klik OK

### 2. Install Board ESP8266

1. Tools → Board → Boards Manager
2. Cari "esp8266"
3. Install "esp8266 by ESP8266 Community"
4. Tunggu hingga selesai

### 3. Konfigurasi

Sebelum upload, ubah konfigurasi di file `.ino`:

```cpp
// WiFi Configuration
#define WIFI_SSID "NAMA_WIFI_ANDA"
#define WIFI_PASSWORD "PASSWORD_WIFI_ANDA"

// Firebase Configuration
#define DATABASE_URL "URL_FIREBASE_ANDA"
#define API_KEY "API_KEY_FIREBASE_ANDA"

// Jadwal Penyiraman
int Jam1   = 10;  // Jam penyiraman
int Menit1 = 30;  // Menit penyiraman
int Detik1 = 0;   // Detik penyiraman
```

### 4. Upload Program

1. Hubungkan NodeMCU ke laptop dengan kabel USB
2. Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)
3. Tools → Port → Pilih port yang sesuai
4. Klik tombol Upload (→)
5. Tunggu hingga "Done uploading"

## 🔥 Setup Firebase

1. Buat project baru di [Firebase Console](https://console.firebase.google.com/)
2. Aktifkan Realtime Database
3. Atur Rules database:
   ```json
   {
     "rules": {
       ".read": true,
       ".write": true
     }
   }
   ```
4. Ambil Database URL dan API Key dari Project Settings

### Struktur Database Firebase

```
monitoring-pupuk/
├── Kondisi: "0" atau "1"  (0 = Pompa Mati, 1 = Pompa Menyala)
└── Status: "Full" / "Sedang" / "Hampir-Habis" / "Habis"
```

## 📱 Integrasi dengan Aplikasi Android

Folder `Android application/` berisi aplikasi Android untuk monitoring dan kontrol sistem (dalam pengembangan).

## Dokumentasi

Folder `Documentation/` berisi:
- Diagram rangkaian (Diagram.jpeg)
- Schematic (Schematic.png)
- Layout PCB Top & Bottom view
- Screenshot Firebase setup
- Flowchart sistem

## Troubleshooting

### ESP8266 tidak terdeteksi
- Pastikan driver CH340 sudah terinstall
- Coba port USB yang berbeda
- Gunakan kabel USB yang mendukung data transfer

### Gagal connect ke WiFi
- Periksa SSID dan password
- Pastikan WiFi 2.4GHz (ESP8266 tidak support 5GHz)
- Periksa signal WiFi

### Gagal connect ke Firebase
- Periksa Database URL dan API Key
- Pastikan Realtime Database sudah aktif
- Periksa Rules database

## Status Pengembangan

- [x] Kontrol pompa via Firebase
- [x] Monitoring level pupuk
- [x] Koneksi WiFi
- [ ] Penjadwalan otomatis aktif
- [ ] Aplikasi Android
- [ ] Notifikasi push

## Author

**Fachrain Azis**

## License

Project ini bersifat open source dan bebas digunakan untuk keperluan pembelajaran.

## Kontribusi

Kontribusi, issues, dan feature requests sangat diterima!

---

⭐ Jika project ini bermanfaat, jangan lupa beri star!
