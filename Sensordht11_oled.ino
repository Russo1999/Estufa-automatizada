#include <DHT.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// === Configuração do DHT11 ===
DHT sensor(A0, DHT11);  // Sensor no pino A0
float h, t;

// === Configuração do display OLED ===
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  Serial.begin(9600);
  sensor.begin();
  delay(1000);

  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("Erro ao iniciar o display OLED"));
    for (;;);
  }

  display.clearDisplay();
  display.setTextSize(1,3);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(15, 25);
  display.println("Estufa Inteligente");
  display.display();
  delay(2000);
}

void loop() {
  h = sensor.readHumidity();
  t = sensor.readTemperature();

  if (isnan(h) || isnan(t)) {
    Serial.println("Erro ao ler o sensor DHT11");
    display.clearDisplay();
    display.setCursor(10, 25);
    display.setTextSize(1);
    display.println("Erro no sensor!");
    display.display();
    delay(2000);
    return;
  }

  // Exibe no Serial
  Serial.print("Umidade: ");
  Serial.print(h);
  Serial.print("% \t");
  Serial.print("Temperatura: ");
  Serial.print(t);
  Serial.println("°C");

  // === Display OLED ===
  display.clearDisplay();

  // Cabeçalho
  display.setTextSize(1);
  display.setCursor(20, 0);
  display.println("Estufa Inteligente");

  // Linha separadora
  display.drawLine(0, 10, 128, 10, SSD1306_WHITE);

  // Umidade
  display.setCursor(0, 15);
  display.setTextSize(1);
  display.print("Umidade:");
  display.setTextSize(2);
  display.setCursor(80, 13);
  display.print((int)h);
  display.print("%");

  // Temperatura
  display.setCursor(0, 40);
  display.setTextSize(1);
  display.print("Temperatura:");
  display.setTextSize(1,4);
  display.setCursor(80, 38);
  display.print(t, 1);
  display.print((char)247); // Símbolo de grau
  display.print("C");

  display.display();
  delay(2000);
}
