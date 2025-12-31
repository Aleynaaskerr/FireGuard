#Bilgisayarda pip install pyserial google-generativeai yazarak kütüphaneleri kurulmalıdır.


import serial
import google.generativeai as genai
import time

# --- AYARLAR ---
SERIAL_PORT = 'COM3' # Arduino'nun bağlı olduğu port (Aygıt yöneticisinden bakın)
BAUD_RATE = 115200
genai.configure(api_key="SENIN_API_KEYIN")

model = genai.GenerativeModel('gemini-pro')

def analyze_with_ai(data):
    try:
        # Veriyi parçala
        node_id, temp, hum, smoke, soil = data.split(',')
        
        prompt = f"""
        Orman yangını takip sisteminden veri geldi:
        Ağaç No: {node_id}
        Sıcaklık: {temp}°C
        Nem: %{hum}
        Duman Sensör Değeri: {smoke} (0-1024)
        Toprak Nemi: {soil} (0-1024)
        
        Bu verileri analiz et. Eğer duman 400'den büyük ve sıcaklık 40'tan fazlaysa KRİTİK de. 
        Kısa, profesyonel bir risk raporu yaz.
        """
        
        response = model.generate_content(prompt)
        print(f"\n--- AI ANALİZİ (Düğüm {node_id}) ---")
        print(response.text)
        print("------------------------------\n")
        
    except Exception as e:
        print("Analiz hatası:", e)

# Seri Portu Başlat
try:
    ser = serial.Serial(SERIAL_PORT, BAUD_RATE)
    print("Sistem dinleniyor...")
    while True:
        if ser.in_waiting > 0:
            line = ser.readline().decode('utf-8').strip()
            print(f"Ham Veri Geldi: {line}")
            analyze_with_ai(line)
        time.sleep(1)
except KeyboardInterrupt:
    ser.close()
    print("Sistem kapatıldı.")