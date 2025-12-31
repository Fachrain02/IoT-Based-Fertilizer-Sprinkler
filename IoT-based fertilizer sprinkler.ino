#include <NTPClient.h>
#include <ESP8266WiFi.h>
#include <WiFiUdp.h>

const long utcOffsetInSeconds = 25200;

char daysOfTheWeek[7][12] = {"Minggu", "Senin", "Selasa", "Rabu", "Kamis", "Jum'at", "Sabtu"};
WiFiUDP ntpUDP;
NTPClient waktu(ntpUDP, "id.pool.ntp.org", utcOffsetInSeconds);

#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>

#define WIFI_SSID "your-ssid"
#define WIFI_PASSWORD "your-password"

#define DATABASE_URL "your-database-url.firebaseio.com/"
#define API_KEY "your-firebase-api-key"

FirebaseData fbdo;

#define full D0
#define sedang D1
#define habis D2

#define POMPA D3

//WAKTU PENYIRAMAN PUPUK
int Jam1   = 10;
int Menit1 = 30;
int Detik1 = 0;

int kondisi = 0;

void setup() {
  Serial.begin(115200);

  pinMode(full,  INPUT);
  pinMode(sedang, INPUT);
  pinMode(habis, INPUT);
  pinMode(POMPA, OUTPUT);
  digitalWrite(POMPA, HIGH);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    Serial.print(".");
    delay(300);
  }
  Serial.println();
  Serial.print("Connected with IP: ");
  Serial.println(WiFi.localIP());
  Serial.println();
  Serial.printf("Firebase Client v%s\n\n", FIREBASE_CLIENT_VERSION);

  Firebase.begin(DATABASE_URL, API_KEY);
  Firebase.reconnectWiFi(true);
}

void loop() {
  if (Firebase.getString(fbdo, "Kondisi")) {
    String dataMasuk = fbdo.stringData();
    if (dataMasuk == "1") {
      digitalWrite(POMPA, LOW);
      Serial.println("Pompa Menyala");
    }
    else {
      Serial.println("Pompa Mati");
      digitalWrite(POMPA, HIGH);
    }
  }

  if (digitalRead(full) == LOW && digitalRead(sedang) == LOW && digitalRead(habis) == LOW) {
    kondisi = 3;
    Firebase.setString(fbdo, "Status", "Full");
  }
  else if (digitalRead(full) == HIGH && digitalRead(sedang) == LOW && digitalRead(habis) == LOW) {
    kondisi = 2;
    Firebase.setString(fbdo, "Status", "Sedang");
  }
  else if (digitalRead(full) == HIGH && digitalRead(sedang) == HIGH && digitalRead(habis) == LOW) {
    kondisi = 1;
    Firebase.setString(fbdo, "Status", "Hampir-Habis");
  }
  else if (digitalRead(full) == HIGH && digitalRead(sedang) == HIGH && digitalRead(habis) == HIGH) {
    kondisi = 0;
    Firebase.setString(fbdo, "Status", "Habis");
  }
}

void waktu_online() { 
  waktu.update();
  String hari = daysOfTheWeek[waktu.getDay()];
  int jam = waktu.getHours() + 1;
  if (jam == 24) {
    jam = 0;
  }
  int menit = waktu.getMinutes();
  int detik = waktu.getSeconds();

  if (menit == 29 && detik == 0) {
    digitalWrite(POMPA, LOW);
    delay(10000);
    digitalWrite(POMPA, HIGH);
  }
}
