#include <SPI.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
 
#define SCREEN_WIDTH 128 // Ширина дисплея в пикселях
#define SCREEN_HEIGHT 64 // Высота дисплея в пикселях
#define DHTPIN 8
#define DHTTYPE DHT22
 
// Объявляем, что SSD1306 подключен по I2C (SDA, SCL pins)
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
DHT dht(DHTPIN,DHTTYPE);
 
void setup() {
  Serial.begin(115200);
// инициализация и очистка дисплея
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { // Address 0x3D for 128x64
    Serial.println(F("SSD1306 allocation failed"));
    for(;;);
  }
  delay(1000);
  display.clearDisplay();
 
  display.setTextSize(2); // установка размера шрифта
  display.setTextColor(WHITE); // установка цвета текста
  display.setCursor(0, 20); // установка курсора
  // Display static text
  display.println("HELLO!");
  display.display();
  display.setTextSize(1);

  //Датчик влажности и температуры
  Serial.begin(9600);
  Serial.println("DHT22 test!");
  dht.begin();

}
 
void loop() {
  delay(2000); // 2 секунды задержки

  display.clearDisplay();
  display.setCursor(0, 0);
  display.setTextSize(2);
  display.println("STATS:");
  display.setCursor(0, 17);

  float h = dht.readHumidity(); //Измеряем влажность
  float t = dht.readTemperature(); //Измеряем температуру
  
  if (isnan(h) || isnan(t)) {  // Проверка. Если не удается считать показания, выводится «Ошибка считывания», и программа завершает работу
    Serial.println("Ошибка считывания");
    display.println("Error...");
    display.display();
    return;
  }
  h=h/100;
  t=t/10;

  Serial.print("Влажность: ");
  Serial.print(h);
  Serial.print(" %\t");
  Serial.print("Температура: ");
  Serial.print(t);
  Serial.println(" *C "); //Вывод показателей на экран

  display.print("H: ");
  display.print(h);
  display.print(" %");
  display.println();
  display.print("t: ");
  display.print(t);
  display.println(" C"); //Вывод показателей на экран
  display.display(); 
}