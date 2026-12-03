<p align="center">
  <img src="docs/banner.gif" alt="XIAO ESP32-S3 GIF Player: animasi diputar di layar TFT 240x240" width="100%">
</p>

<p align="center">
  <img src="https://img.shields.io/badge/Arduino-IDE%202.x-00878F?logo=arduino&logoColor=white" alt="Arduino IDE">
  <img src="https://img.shields.io/badge/MCU-XIAO%20ESP32--S3-E7352C?logo=espressif&logoColor=white" alt="XIAO ESP32-S3">
  <img src="https://img.shields.io/badge/layar-ST7789%20240%C3%97240-1B3A6B" alt="ST7789 240x240">
  <img src="https://img.shields.io/badge/status-berjalan%20di%20perangkat-2EA043" alt="Status">
  <img src="https://img.shields.io/badge/lisensi-MIT-8B949E" alt="Lisensi MIT">
</p>

# XIAO ESP32-S3 GIF Player

**Pemutar animasi GIF untuk layar TFT IPS 1,3" 240×240 berbasis Seeed XIAO ESP32-S3.** Animasi disimpan langsung di flash mikrokontroler sebagai array C, jadi tidak perlu SD card. Begitu board mendapat daya, GIF langsung berputar terus-menerus, tanpa laptop.

## ✨ Sorotan

| | |
|---|---|
| 🧠 **Otak** | Seeed XIAO ESP32-S3 |
| 🖥️ **Layar** | TFT IPS 1,3" 240×240, driver ST7789, SPI 40 MHz |
| 🎞️ **Animasi** | 163 frame, 1,26 MB, tersimpan di flash (tanpa SD card) |
| 💾 **Memori** | Program 1,6 MB (48% dari partisi default 3 MB), RAM global 47 KB (14%) |
| 🪄 **Transparansi** | 151 dari 163 frame memakai piksel transparan; hanya piksel yang berubah yang dikirim ke layar |
| ✅ **Verifikasi** | 163 frame × 3 putaran identik piksel-per-piksel dengan decoder Pillow dan ffmpeg (diuji di PC), lalu dijalankan di perangkat asli ([video](docs/demo.mp4)) |
| 🔋 **Mandiri** | Cukup charger HP, power bank, atau LiPo 1S; tidak butuh laptop setelah di-upload |

## 🎥 Bukti di Perangkat

<p align="center">
  <a href="docs/demo.mp4"><img src="docs/demo.gif" alt="Rangkaian XIAO ESP32-S3 dan TFT 240x240 di breadboard sedang memutar animasi GIF" width="60%"></a>
  <br><sub>Rangkaian asli di breadboard, sedang memutar animasi dari flash. Klik gambar untuk video lengkap (<a href="docs/demo.mp4">demo.mp4</a>, 6 detik).</sub>
</p>

## 🔌 Rangkaian

<p align="center">
  <img src="docs/schematic.png" alt="Skematik wiring XIAO ESP32-S3 ke TFT ST7789" width="80%">
</p>

| Pin TFT | Pin XIAO | GPIO | Fungsi |
|:-:|:-:|:-:|---|
| GND | GND | – | Ground |
| VCC | 3V3 | – | Catu 3,3 V |
| SCL | D8 | 7 | SPI clock (SCK) |
| SDA | D10 | 9 | SPI data (MOSI) |
| RES | D3 | 4 | Reset layar |
| DC | D1 | 2 | Data / Command |
| BLK | D0 | 1 | Backlight |

> [!NOTE]
> Modul 8 pin (ada pin **CS**)? Sambungkan CS ke **GND**. Hubungkan VCC ke **3V3**, bukan 5V, kecuali modul Anda punya regulator sendiri.

Pin RES, DC, dan BLK sengaja dipasang di D3, D1, dan D0 supaya kabel tidak saling bersilangan saat dirakit di breadboard. SPI tetap memakai pin bawaan XIAO (D8 dan D10).

## 🧰 Komponen

| Jumlah | Komponen |
|:-:|---|
| 1 | Seeed Studio XIAO ESP32-S3 |
| 1 | Modul TFT IPS 1,3" 240×240 ST7789 (7 pin, SPI) |
| 7 | Kabel jumper female–female (atau breadboard + jumper male–male) |
| 1 | Kabel USB-C **data** (bukan kabel charge saja) |

## 🚀 Cara Upload

1. **Board Manager**: pasang **esp32 by Espressif Systems versi 3.x**. Versi 2.x tidak bisa mengompilasi library layarnya.
2. **Library Manager**: pasang **GFX Library for Arduino** (Moon On Our Nation) dan **AnimatedGIF** (Larry Bank).
3. Unduh repo ini (**Code → Download ZIP**), lalu **ekstrak dulu**.
   > ⚠️ **Penting:** jangan membuka `.ino` langsung dari dalam ZIP. Windows hanya menyalin file `.ino` ke folder sementara, sehingga muncul error `Caprigifcropted-ezgif_com-optimize.h: No such file or directory`.
4. Buka `GIF_Player/GIF_Player.ino`. Pastikan ada dua tab: `.ino` dan `.h`.
5. Pilih board **XIAO_ESP32S3** dan port COM-nya. Setting lain biarkan default.
6. Klik **Upload**. Kalau port tidak muncul, tahan tombol **BOOT** sambil mencolok USB.

## ⚙️ Cara Kerja

```mermaid
flowchart LR
    A["Flash ESP32-S3<br/>array GIF 1,26 MB"] --> B["AnimatedGIF<br/>decode 1 frame"]
    B --> C["GIFDraw()<br/>per baris, lewati<br/>piksel transparan"]
    C --> D["Arduino_GFX<br/>RGB565 via SPI 40 MHz"]
    D --> E["ST7789<br/>240×240 IPS"]
    E -.->|frame terakhir → reset| B
```

1. GIF diubah menjadi array byte C (`.h`) dan ikut tertanam di firmware.
2. Library **AnimatedGIF** mendekode satu frame, lalu memanggil `GIFDraw()` untuk setiap baris piksel.
3. `GIFDraw()` mengubah indeks palet menjadi warna RGB565 dan **melewati piksel transparan**, sehingga isi frame sebelumnya tetap tampil. Banyak GIF hasil optimasi (termasuk animasi ini) hanya menyimpan bagian yang berubah.
4. `playFrame(true, …)` menunggu sesuai durasi tiap frame, jadi kecepatan animasi sama dengan GIF aslinya. Setelah frame terakhir, `reset()` mengulang dari awal.

> Mode `GIF_DRAW_COOKED` milik AnimatedGIF sebenarnya lebih ringkas, tetapi saat diuji menghasilkan gambar rusak mulai frame ke-2. Karena itu proyek ini memakai mode RAW yang sudah terverifikasi.

## 🎨 Ganti dengan GIF Sendiri

1. Ubah ukuran atau crop GIF menjadi **240×240** (misalnya di [ezgif.com](https://ezgif.com/crop)). Ukuran maksimal sekitar **2,9 MB** agar muat di partisi default.
2. Ubah GIF menjadi file `.h` dengan Python (jalankan di folder tempat GIF berada):
   ```bash
   python -c "d=open('animasi.gif','rb').read();open('animasi.h','w').write('static const uint8_t gif_data[] PROGMEM = {'+','.join(hex(b) for b in d)+'};')"
   ```
3. Letakkan `animasi.h` di folder `GIF_Player/`, lalu di `GIF_Player.ino`:
   - ganti `#include "Caprigifcropted-ezgif_com-optimize.h"` menjadi `#include "animasi.h"`
   - ganti kedua `Caprigifcropted_ezgif_com_optimize` menjadi `gif_data`
4. Upload ulang.

## 🛠️ Troubleshooting

| Gejala | Solusi |
|---|---|
| `...optimize.h: No such file or directory` | Ekstrak ZIP dulu; jangan buka `.ino` dari dalam ZIP |
| `esp32-hal-periman.h: No such file` | Core ESP32 masih 2.x; perbarui ke 3.x di Board Manager |
| Gambar bergeser / ada garis sampah | Ubah offset `80` di konstruktor `Arduino_ST7789` menjadi `0` |
| Warna terbalik (negatif) | Ganti `true /* IPS */` menjadi `false` |
| Gambar bersemut (noise) | Turunkan `40000000` menjadi `20000000`; perpendek kabel jumper |
| Layar putih/hitam saja | Cek wiring RES, DC, dan VCC (harus 3V3) |
| Port COM tidak muncul | Pakai kabel USB data; tahan **BOOT** saat mencolok |
| Power bank mati sendiri | Arus terlalu kecil untuk power bank tertentu; pakai charger HP atau LiPo |

## 🔋 Tanpa Laptop

Program tersimpan permanen di flash. Kabel boleh dicabut kapan saja selama animasi diputar (kecuali saat proses upload). Sumber daya yang bisa dipakai:

- **Charger HP / power bank** lewat USB-C: kabel apa saja cukup, tidak harus kabel data.
- **LiPo 1S 3,7 V** di pad **BAT+ / BAT−** bagian bawah XIAO: terisi otomatis saat USB dicolok. Perhatikan polaritasnya.

Ingin lebih hemat? Redupkan backlight: ganti `digitalWrite(PIN_BLK, HIGH);` menjadi `analogWrite(PIN_BLK, 128);`.

## 📁 Struktur Repo

```
.
├── GIF_Player/
│   ├── GIF_Player.ino                          # sketch utama
│   └── Caprigifcropted-ezgif_com-optimize.h    # GIF sebagai array C (1,26 MB data)
├── docs/
│   ├── banner.gif                              # pratinjau di README
│   ├── demo.gif                                # cuplikan rangkaian asli
│   ├── demo.mp4                                # video bukti di perangkat
│   ├── schematic.png                           # skematik wiring
│   └── schematic.svg                           # versi vektor skematik
├── LICENSE
└── README.md
```

## 🙏 Kredit

- [AnimatedGIF](https://github.com/bitbank2/AnimatedGIF) oleh Larry Bank: decoder GIF untuk mikrokontroler
- [GFX Library for Arduino](https://github.com/moononournation/Arduino_GFX) oleh moononournation: driver layar ST7789
- Animasi contoh disertakan hanya untuk demo; hak ciptanya tetap milik pembuat aslinya.

## 📜 Lisensi

Kode dirilis di bawah [lisensi MIT](LICENSE).

---

<p align="center"><b>Reyhan Saputra</b> · Teknik Elektro, Universitas Diponegoro · 2026</p>
