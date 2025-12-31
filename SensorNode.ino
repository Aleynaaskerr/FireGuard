
// Donanım: Arduino Nano, LoRa SX1278, MQ-7, DHT11, Kapasitif Nem Sensörü

#include <SPI.h>
#include <LoRa.h>
#include <DHT.h>

// --- AYARLAR ---
#define NODE_ID 1        // Her düğüm için değiştirin: 1, 2, 3
#define BAND 433E6       // 433MHz (Modülünüze göre 868E6 da olabilir)

// Pin Tanımları
#define DHTPIN 3
#define DHTTYPE DHT11
#define MQ7_PIN A0
#define MOISTURE_PIN A1

DHT dht(DHTPIN, DHTTYPE);

void setup() {
  Serial.begin(9600);
  dht.begin();
  
  Serial.println("Düğüm " + String(NODE_ID) + " başlatılıyor...");

  // LoRa Başlatma
  if (!LoRa.begin(BAND)) {
    Serial.println("LoRa hatası!");
    while (1);
  }
  
  // Menzili artırmak için güç ayarı
  LoRa.setTxPower(20); 
}

void loop() {
  // Sensör Okumaları
  float t = dht.readTemperature();
  float h = dht.readHumidity();
  int smoke = analogRead(MQ7_PIN);
  int soil = analogRead(MOISTURE_PIN);

  // Hata kontrolü
  if (isnan(t) || isnan(h)) {
    Serial.println("DHT okuma hatası!");
    return;
  }

  // Veri Paketleme (CSV Formatı: ID, Sıcaklık, Nem, Duman, ToprakNem)
  String payload = String(NODE_ID) + "," + String(t) + "," + String(h) + "," + String(smoke) + "," + String(soil);

  // Gönderim
  Serial.println("Gönderiliyor: " + payload);
  LoRa.beginPacket();
  LoRa.print(payload);
  LoRa.endPacket();

  delay(10000); // 10 saniyede bir veri gönder (Öğrenci projesi için ideal hız)
}
