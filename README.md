FireGuard: Akıllı Orman Yangını Erken Tespit Sistemi
FireGuard, Muş Alparslan Üniversitesi robotik kodlama dersi kapsamında, LoRa teknolojisi ve Yapay Zeka (LLM) entegrasyonu ile orman yangınlarını erkenden tespit etmek amacıyla geliştirilmiş bir projedir.

Proje Hakkında
  Sistem, ormanlık alanlara dağıtılan sensör düğümlerinden gelen verileri merkezi bir istasyonda toplar. Bu veriler daha sonra yapay zeka tarafından analiz edilerek hatalı alarmları önler ve yangın riskini raporlar.

Temel Özellikler:
  LoRa Haberleşme: Hücresel ağın olmadığı bölgelerde SX1278 modülleri ile uzun menzilli iletişim.
  Yapay Zeka Analizi: Gemini AI API kullanarak duman, sıcaklık ve toprak nemi verilerinin profesyonel analizi.
  Erken Uyarı: Duman ve ani sıcaklık değişimlerini algılayarak merkez istasyona anlık veri aktarımı.

Depo İçeriği
  Depoda bulunan dosyalar ve görevleri şunlardır:
  SensorNode.ino: Arduino Nano kartlarına yüklenen, sensör verilerini (Duman, Sıcaklık, Nem, Toprak Nemi) okuyup LoRa üzerinden gönderen kod.
  Gateway.ino: Merkez istasyondaki kartın LoRa paketlerini karşılayıp USB üzerinden bilgisayara (Python köprüsüne) aktardığı kod.
  ai_analyzer.py: Bilgisayarda çalışan, gelen verileri yapay zekaya (LLM) gönderen ve risk raporu oluşturan Python yazılımı.

Kullanılan Donanımlar
  Mikrodenetleyici: Arduino Nano & UNO
  Haberleşme: SX1278 LoRa Modülleri
  Sensörler: MQ-7/9 (Duman), Kapasitif Toprak Nem Sensörü, DHT11 (Sıcaklık/Nem)
  Bağlantı: ESP8266 WiFi Modülü (Merkez için)

Kurulum ve Kullanım
- Arduino dosyalarını (.ino) ilgili kartlara Arduino IDE üzerinden yükleyin.
- Python kütüphanelerini kurun: pip install pyserial google-generativeai.
- ai_analyzer.py içerisine API anahtarınızı ekleyin.
- Python kodunu çalıştırarak sistemi izlemeye başlayın.

Ekip Üyeleri
- Aleyna Asker
- Melike Çiçen
- Güllü Aleyna Türkmen

Bu proje Muş Alparslan Üniversitesi bünyesinde geliştirilmiştir.
