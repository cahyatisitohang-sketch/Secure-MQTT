/*
 * Papan Kejadian Suara via MQTT
 * ESP32 + KY-037 + MAX7219
 *
 * Publish suara : .../suara
 * Subscribe LED : .../led
 * Perintah LED  : STAR, LOVE, OFF
 *
 * Broker       : Mosquitto lokal
 * Autentikasi  : Username dan password
 */

// ========================
// LIBRARY
// ========================

#include <Arduino.h>
#include <WiFi.h>
#include <PubSubClient.h>
#include <LedControl.h>
#include "secrets.h"


// ========================
// PIN PERANGKAT
// ========================

#define SOUND_PIN 21

#define DIN_PIN 23
#define CLK_PIN 18
#define CS_PIN  5


// ========================
// MQTT TOPIC
// ========================

const char* TOPIC_SUARA =
  "polibatam/if316/3312501031-3312501040/suara";

const char* TOPIC_LED =
  "polibatam/if316/3312501031-3312501040/led";


// ========================
// KONEKSI WIFI DAN MQTT
// ========================

WiFiClient wifiClient;
PubSubClient mqtt(wifiClient);

LedControl lc = LedControl(
  DIN_PIN,
  CLK_PIN,
  CS_PIN,
  1
);


// ========================
// POLA LED MATRIX
// ========================

byte bintang[8] = {
  B10011001,
  B01011010,
  B00111100,
  B11111111,
  B11111111,
  B00111100,
  B01011010,
  B10011001
};

byte hati[8] = {
  B00011100,
  B00111110,
  B01111110,
  B11111100,
  B11111100,
  B01111110,
  B00111110,
  B00011100
};


// ========================
// VARIABEL SUARA
// ========================

volatile bool suaraTerdeteksi = false;

int jumlahSuara = 0;

bool manual = false;

unsigned long waktuNyala = 0;

const unsigned long LAMA_NYALA = 1000;


// Menandai gambar yang sedang ditampilkan

enum ModeLED {
  LED_PADAM,
  LED_BINTANG,
  LED_HATI
};

ModeLED modeLED = LED_PADAM;


// ========================
// INTERRUPT SENSOR
// ========================

void IRAM_ATTR isrSuara() {
  suaraTerdeteksi = true;
}


// ========================
// FUNGSI LED MATRIX
// ========================

void tampilBintang() {

  lc.shutdown(0, false);

  for (int baris = 0; baris < 8; baris++) {
    lc.setRow(0, baris, bintang[baris]);
  }

  modeLED = LED_BINTANG;
}


void tampilHati() {

  lc.shutdown(0, false);

  for (int baris = 0; baris < 8; baris++) {
    lc.setRow(0, baris, hati[baris]);
  }

  modeLED = LED_HATI;
}


void padam() {

  lc.clearDisplay(0);
  lc.shutdown(0, true);

  modeLED = LED_PADAM;
}


// ========================
// CALLBACK MQTT
// ========================

void onPesan(
  char* topic,
  byte* payload,
  unsigned int len
) {

  String pesan = "";

  for (unsigned int i = 0; i < len; i++) {
    pesan += (char)payload[i];
  }

  pesan.trim();

  Serial.print("Topic masuk: ");
  Serial.println(topic);

  Serial.print("Perintah masuk: ");
  Serial.println(pesan);

  if (String(topic) != TOPIC_LED) {
    return;
  }

  if (pesan == "STAR") {

    manual = true;
    tampilBintang();

    Serial.println("Menampilkan bintang");

  }

  else if (pesan == "LOVE") {

    manual = true;
    tampilHati();

    Serial.println("Menampilkan hati");

  }

  else if (pesan == "OFF") {

    manual = false;

    waktuNyala = millis();

    padam();

    Serial.println("LED dimatikan");

  }

  else {

    Serial.println("Perintah tidak dikenal");

  }
}


// ========================
// KONEKSI MQTT
// ========================

void konekMQTT() {

  while (
    WiFi.status() == WL_CONNECTED &&
    !mqtt.connected()
  ) {

    String clientId =
      "esp32-" +
      String((uint32_t)ESP.getEfuseMac(), HEX);

    Serial.println();
    Serial.println("Menghubungkan ke broker Mosquitto...");

    Serial.print("Broker: ");
    Serial.println(MQTT_BROKER);

    Serial.print("Username: ");
    Serial.println(MQTT_USERNAME);

    // Koneksi menggunakan username dan password

    if (
      mqtt.connect(
        clientId.c_str(),
        MQTT_USERNAME,
        MQTT_PASSWORD
      )
    ) {

      Serial.println("MQTT berhasil terhubung!");

      bool berhasil = mqtt.subscribe(TOPIC_LED);

      if (berhasil) {

        Serial.print("Subscribe berhasil: ");
        Serial.println(TOPIC_LED);

      } else {

        Serial.println("Subscribe gagal");

      }

    }

    else {

      Serial.print("Koneksi MQTT gagal, kode: ");
      Serial.println(mqtt.state());

      delay(3000);

    }
  }
}


// ========================
// SETUP
// ========================

void setup() {

  Serial.begin(115200);


  // Inisialisasi MAX7219

  lc.shutdown(0, false);
  lc.setIntensity(0, 8);
  lc.clearDisplay(0);


  // Inisialisasi sensor suara

  pinMode(SOUND_PIN, INPUT);

  attachInterrupt(
    digitalPinToInterrupt(SOUND_PIN),
    isrSuara,
    RISING
  );


  // ========================
  // KONEKSI WIFI
  // ========================

  WiFi.mode(WIFI_STA);

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  Serial.println();
  Serial.print("Menghubungkan ke Wi-Fi: ");
  Serial.println(WIFI_SSID);

  int percobaan = 0;

  while (
    WiFi.status() != WL_CONNECTED &&
    percobaan < 30
  ) {

    delay(500);
    Serial.print(".");

    percobaan++;
  }

  Serial.println();

  if (WiFi.status() == WL_CONNECTED) {

    Serial.println("Wi-Fi tersambung!");

    Serial.print("IP ESP32: ");
    Serial.println(WiFi.localIP());

  }

  else {

    Serial.println("Wi-Fi gagal tersambung!");

    Serial.print("Kode status Wi-Fi: ");
    Serial.println(WiFi.status());

    Serial.println(
      "Periksa SSID, password, dan jaringan Wi-Fi."
    );

    return;
  }


  // ========================
  // KONFIGURASI MQTT
  // ========================

  mqtt.setServer(MQTT_BROKER, MQTT_PORT);

  mqtt.setCallback(onPesan);

  mqtt.setBufferSize(256);


  // Menghubungkan ke broker

  konekMQTT();

}


// ========================
// LOOP UTAMA
// ========================

void loop() {

  // Periksa koneksi Wi-Fi

  if (WiFi.status() != WL_CONNECTED) {

    WiFi.reconnect();

    delay(500);

    return;
  }


  // Periksa koneksi MQTT

  if (!mqtt.connected()) {

    konekMQTT();

  }


  // Memproses pesan MQTT masuk

  mqtt.loop();


  // ========================
  // MEMBACA STATUS SENSOR
  // ========================

  bool adaSuara = false;

  noInterrupts();

  if (suaraTerdeteksi) {

    suaraTerdeteksi = false;

    adaSuara = true;

  }

  interrupts();


  // ========================
  // JIKA SENSOR MENDETEKSI SUARA
  // ========================

  if (adaSuara) {

    jumlahSuara++;

    waktuNyala = millis();


    // Sensor menampilkan bintang
    // jika mode manual tidak aktif

    if (!manual) {

      tampilBintang();

    }


    // Membuat data JSON

    String body =
      "{\"suara\":true,\"jumlah\":" +
      String(jumlahSuara) + "}";


    // Publish data ke broker MQTT

    bool terkirim = mqtt.publish(
      TOPIC_SUARA,
      body.c_str()
    );


    Serial.print("Publish: ");
    Serial.println(body);

    Serial.print("Status publish: ");

    Serial.println(
      terkirim ? "BERHASIL" : "GAGAL"
    );

  }


  // ========================
  // LED PADAM OTOMATIS
  // ========================

  // Bintang dari sensor padam setelah 1 detik.
  // Gambar yang dipilih dari web tidak padam otomatis.

  if (
    !manual &&
    modeLED == LED_BINTANG &&
    millis() - waktuNyala >= LAMA_NYALA
  ) {

    padam();

  }

}