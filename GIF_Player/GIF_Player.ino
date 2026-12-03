/*******************************************************************************
 * GIF Player - Seeed XIAO ESP32-S3 + TFT IPS 1.3" 240x240 (ST7789)
 *
 * Library (Arduino IDE > Library Manager):
 *   - "GFX Library for Arduino" oleh Moon On Our Nation
 *   - "AnimatedGIF" oleh Larry Bank
 * Board: "XIAO_ESP32S3" (paket esp32 by Espressif), setting lain biarkan default.
 * File Caprigifcropted-ezgif_com-optimize.h harus satu folder dengan .ino ini.
 *
 * Wiring (modul 7 pin):
 *   TFT GND -> GND          TFT VCC -> 3V3
 *   TFT SCL -> D8 (GPIO7)   TFT SDA -> D10 (GPIO9)
 *   TFT RES -> D3 (GPIO4)   TFT DC  -> D1 (GPIO2)
 *   TFT BLK -> D0 (GPIO1)   TFT CS (kalau modul punya) -> GND
 ******************************************************************************/
#include <Arduino_GFX_Library.h>
#include <AnimatedGIF.h>
#include "Caprigifcropted-ezgif_com-optimize.h"

#define PIN_SCK 7   // D8
#define PIN_MOSI 9  // D10
#define PIN_RST 4   // D3
#define PIN_DC 2    // D1
#define PIN_BLK 1   // D0

Arduino_DataBus *bus = new Arduino_ESP32SPI(PIN_DC, GFX_NOT_DEFINED /* CS */, PIN_SCK, PIN_MOSI, GFX_NOT_DEFINED /* MISO */);
// offset (0,0,0,80): panel ST7789 240x240 memakai RAM 240x320
Arduino_GFX *gfx = new Arduino_ST7789(bus, PIN_RST, 0, true /* IPS */, 240, 240, 0, 0, 0, 80);

AnimatedGIF gif;

// Dipanggil per baris. Piksel transparan dilewati agar isi frame sebelumnya tetap
// (151 dari 163 frame GIF ini memakai transparansi).
// shortcut: mode GIF_DRAW_COOKED lebih ringkas tapi hasilnya rusak saat diuji, jadi pakai RAW.
void GIFDraw(GIFDRAW *pDraw)
{
  uint16_t line[240];
  uint8_t *s = pDraw->pPixels;
  int y = pDraw->iY + pDraw->y;
  int w = min(pDraw->iWidth, 240 - pDraw->iX);
  if (y >= 240 || w < 1)
    return;

  int x = 0;
  while (x < w)
  {
    while (x < w && pDraw->ucHasTransparency && s[x] == pDraw->ucTransparent)
      x++;  // lewati piksel transparan
    int n = 0;
    while (x + n < w && !(pDraw->ucHasTransparency && s[x + n] == pDraw->ucTransparent))
    {
      line[n] = pDraw->pPalette[s[x + n]];
      n++;
    }
    if (n)
      gfx->draw16bitBeRGBBitmap(pDraw->iX + x, y, line, n, 1);
    x += n;
  }
}

void setup()
{
  Serial.begin(115200);
  pinMode(PIN_BLK, OUTPUT);
  digitalWrite(PIN_BLK, LOW);  // backlight mati sampai layar bersih, hindari kedip noise

  if (!gfx->begin(40000000))  // 40 MHz; jika gambar noise, turunkan ke 20000000
    Serial.println("Layar gagal init, cek wiring");
  gfx->fillScreen(RGB565_BLACK);
  digitalWrite(PIN_BLK, HIGH);

  gif.begin(GIF_PALETTE_RGB565_BE);
  if (!gif.open((uint8_t *)Caprigifcropted_ezgif_com_optimize, sizeof(Caprigifcropted_ezgif_com_optimize), GIFDraw))
  {
    Serial.printf("GIF gagal dibuka, error %d\n", gif.getLastError());
    gfx->setTextColor(RGB565_RED);
    gfx->println("GIF error");
    while (true) delay(1000);
  }
}

void loop()
{
  if (gif.playFrame(true, NULL) <= 0)  // true = tunggu sesuai durasi frame GIF
    gif.reset();                        // frame terakhir -> ulang dari awal
}
