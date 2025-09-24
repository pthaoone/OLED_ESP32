// ====== ESP32 + DHT11 (GPIO 23) + OLED SSD1306 (I2C: SDA=21, SCL=22) ======
#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "DHT.h"

// --- Chân kết nối ---
#define DHTPIN   23
#define DHTTYPE  DHT11

#define I2C_SDA  21
#define I2C_SCL  22
#define OLED_ADDR 0x3C          // Thường là 0x3C; một số module có thể là 0x3D

// --- OLED ---
#define SCREEN_WIDTH  128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1         // Không dùng chân reset riêng
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// --- DHT ---
DHT dht(DHTPIN, DHTTYPE);

void drawCenteredText(const String &line1, const String &line2) {
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);

  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println(F("ESP32 + DHT11"));

  display.setTextSize(2);
  // Canh giữa đơn giản bằng cách ước lượng độ dài
  int16_t x1, y1;
  uint16_t w, h;

  display.getTextBounds(line1, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 18);
  display.println(line1);

  display.getTextBounds(line2, 0, 0, &x1, &y1, &w, &h);
  display.setCursor((SCREEN_WIDTH - w) / 2, 42);
  display.println(line2);

  display.display();
}

void setup() {
  Serial.begin(115200);
  delay(100);

  // Khởi tạo I2C đúng chân cho ESP32
  Wire.begin(I2C_SDA, I2C_SCL);

  // Khởi tạo OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println(F("Khong tim thay OLED SSD1306. Kiem tra day I2C/addr!"));
    // Không return để Serial còn chạy; nhưng màn hình sẽ không hiển thị.
  }
  display.clearDisplay();
  display.display();

  // Khởi tạo DHT
  dht.begin();

  // Màn hình chào
  drawCenteredText("Khoi dong...", "DHT11 + OLED");
  delay(1000);
}

void loop() {
  // DHT11 đọc chậm, nên delay ~1-2s giữa các lần đọc
  float h = dht.readHumidity();
  float t = dht.readTemperature();       // °C
  // float f = dht.readTemperature(true); // °F nếu cần

  if (isnan(h) || isnan(t)) {
    Serial.println(F("Doc DHT that bai!"));
    drawCenteredText("DHT LOI", "Thu lai...");
  } else {
    // In Serial
    Serial.print(F("Nhiet do: "));
    Serial.print(t, 1);
    Serial.print(F(" *C  |  Do am: "));
    Serial.print(h, 1);
    Serial.println(F(" %"));

    display.clearDisplay();
    display.setTextColor(SSD1306_WHITE);
    display.setTextSize(2);
    display.setCursor(0, 16);
    display.print("Temp:");
    display.print(t, 1);
    display.println("C");
    
    display.setCursor(0, 40);
    display.print("Hum:");
    display.print(h, 1);
    display.println("%");
    display.display();
  }

  delay(2000); // DHT11 khuyến nghị >=1s; 2s cho ổn định
}
