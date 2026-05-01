#include <ESP8266WiFi.h>

extern "C" {
  #include "user_interface.h"
}

String ssid = "YOUR_TEXT_HERE";
int numberOfBeacons = NUMBER_HERE;
byte channel;

uint8_t packet[128] = { 0x80, 0x00, 0x00, 0x00, 
                        0xff, 0xff, 0xff, 0xff, 0xff, 0xff, 
                        0x01, 0x02, 0x03, 0x04, 0x05, 0x06,
                        0x01, 0x02, 0x03, 0x04, 0x05, 0x06, 
                        0xc0, 0x6c, 
                        0x83, 0x51, 0xf7, 0x8f, 0x0f, 0x00, 0x00, 0x00, 
                        0x64, 0x00, 
                        0x01, 0x04, 
                
                        0x00, 0x06, 0x72, 0x72, 0x72, 0x72, 0x72, 0x72,
                        0x01, 0x08, 0x82, 0x84,
                        0x8b, 0x96, 0x24, 0x30, 0x48, 0x6c, 0x03, 0x01, 
                        0x04};                       


void setup() {
  delay(500);
  wifi_set_opmode(STATION_MODE);
  wifi_promiscuous_enable(1); 
}



void loop() { 
  for (int i = 0; i < numberOfBeacons; i++) {
    
    channel = 1; // Daha stabil bir sonuç için şimdilik kanalı sabitleyelim
    wifi_set_channel(channel);

    // Rastgele MAC adresi oluşturma
    for(int j = 10; j <= 15; j++) {
      byte mac = random(256);
      packet[j] = packet[j+6] = mac;
    }
    packet[10] &= 0xFE; 

    // --- KRİTİK DÜZELTME BURASI ---
    // SSID ismini her seferinde temizleyip yeniden yazıyoruz
    String currentSSID = ssid + " " + String(i); // nesquikk 0, nesquikk 1...
    int ssidLen = currentSSID.length();

    packet[36] = 0x00;        // SSID Tag ID (Her zaman 0 olmalı)
    packet[37] = ssidLen;     // SSID Uzunluğu
    
    for (int k = 0; k < ssidLen; k++) {
      packet[38 + k] = currentSSID[k];
    }

    // Kanal Tag'ini (Tag 3) SSID'nin hemen arkasına ekliyoruz
    int tag1Index = 38 + ssidLen; 
    // Tag 1: Desteklenen Hızlar (Statik olarak ekliyoruz ki paket bozulmasın)
    packet[tag1Index] = 0x01; packet[tag1Index+1] = 0x08;
    packet[tag1Index+2] = 0x82; packet[tag1Index+3] = 0x84;
    packet[tag1Index+4] = 0x8b; packet[tag1Index+5] = 0x96;
    packet[tag1Index+6] = 0x24; packet[tag1Index+7] = 0x30;
    packet[tag1Index+8] = 0x48; packet[tag1Index+9] = 0x6c;

    // Tag 3: Kanal Bilgisi
    int tag3Index = tag1Index + 10;
    packet[tag3Index] = 0x03; 
    packet[tag3Index + 1] = 0x01; 
    packet[tag3Index + 2] = channel;

    // Toplam paket boyutunu hesapla ve gönder
    int totalSize = tag3Index + 3;
    wifi_send_pkt_freedom(packet, totalSize, 0);
    
    delay(1); 
  }
  delay(10); 
}
