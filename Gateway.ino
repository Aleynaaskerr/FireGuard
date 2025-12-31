//Donanım: NodeMCU (ESP8266), LoRa SX1278

#include <SPI.h>
#include <LoRa.h>

// NodeMCU LoRa Pin Ayarları
const int csPin = 15;   // D8
const int resetPin = 16; // D0
const int irqPin = 4;    // D2

void setup() {
  Serial.begin(115200); // Laptop ile hızlı haberleşme
  while (!Serial);

  LoRa.setPins(csPin, resetPin, irqPin);

  if (!LoRa.begin(433E6)) {
    Serial.println("LoRa Gateway başlatılamadı!");
    while (1);
  }
  
  Serial.println("--- Gateway Hazır. Veri bekleniyor... ---");
}

void loop() {
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    String receivedData = "";
    while (LoRa.available()) {
      receivedData += (char)LoRa.read();
    }
    
    // Laptop'taki Python kodunun okuması için veriyi basıyoruz
    Serial.println(receivedData);
  }
}