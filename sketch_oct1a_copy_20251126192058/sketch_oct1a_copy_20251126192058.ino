
#include <WiFi.h>
#include <DHT.h>

const char* WIFI_SSID = "GEDUNG B - WPA"; 
const char* WIFI_PASS = "123123123"; 



WiFiClient client; 

// =========================================================
// 3. DEFINISI PIN SENSOR (SESUAI PANDUAN KONEKSI SEBELUMNYA)
// =========================================================
// Sensor DHTxx (Suhu & Kelembaban)
#define DHT_PIN 26
#define DHT_TYPE DHT11 
DHT dht(DHT_PIN, DHT_TYPE);

// Sensor Ultrasonik HY-SRF05 
#define TRIG_PIN 27
#define ECHO_PIN 14

// Sensor IR / Deteksi Objek 
#define IR_PIN 25

// =========================================================
// 4. VARIABEL GLOBAL
// =========================================================
long duration;
float distance_cm;
float h, t; // Kelembaban (Humidity) dan Suhu (Temperature)
int ir_state; // Status deteksi IR (0 atau 1)



// =========================================================
// 5. FUNGSI UNTUK MENGHUBUNGKAN KE WIFI
// =========================================================
void setup_wifi() {
    delay(10);
    Serial.println();
    Serial.print("Menghubungkan ke ");
    Serial.println(WIFI_SSID);

    // KONEKSI WIFI
    WiFi.begin(WIFI_SSID, WIFI_PASS);
    
    while (WiFi.status() != WL_CONNECTED) {
        delay(500);
        Serial.print(".");
    }

    Serial.println("");
    Serial.println("WiFi Terhubung! 🎉");
    Serial.print("Alamat IP: ");
    Serial.println(WiFi.localIP());
}

// =========================================================
// 6. FUNGSI UNTUK MEMBACA DATA SENSOR ULTRASONIK
// =========================================================
float readUltrasonic() {
    // Membersihkan pin Trig
    digitalWrite(TRIG_PIN, LOW);
    delayMicroseconds(2);

    // Mengirim pulsa 10 us untuk memicu
    digitalWrite(TRIG_PIN, HIGH);
    delayMicroseconds(10);
    digitalWrite(TRIG_PIN, LOW);

    // Menerima durasi pulsa Echo
    duration = pulseIn(ECHO_PIN, HIGH);

    // Menghitung jarak: Jarak = (Durasi waktu * Kecepatan suara) / 2
    // Kecepatan suara (di udara): 343 m/s = 0.0343 cm/us
    distance_cm = (duration * 0.0343) / 2;

    return distance_cm;
}

// =========================================================
// 7. SETUP AWAL
// =========================================================
void setup() {
    // Inisialisasi Serial Monitor 
    Serial.begin(115200); 

    // Konfigurasi Pin Sensor
    pinMode(IR_PIN, INPUT);
    pinMode(TRIG_PIN, OUTPUT);
    pinMode(ECHO_PIN, INPUT);
    
    dht.begin(); // Inisialisasi sensor DHT

    // Hubungkan ke WiFi (ThingSpeak.begin dihapus)
    setup_wifi(); 
    
    // Memberikan jeda waktu setelah koneksi WiFi
    delay(2000); 
}

// =========================================================
// 8. LOOP UTAMA
// =========================================================
void loop() {
    // -----------------------------------------------------
    // A. BACA DATA SEMUA SENSOR
    // -----------------------------------------------------
    
    // 1. Baca DHT (Suhu dan Kelembaban)
    h = dht.readHumidity();
    t = dht.readTemperature(); 
    if (isnan(h) || isnan(t)) {
        Serial.println("Gagal membaca dari sensor DHT! (Cek kabel dan power)");
        h = 0; // Atur ke 0 atau nilai default jika gagal
        t = 0;
    }

    // 2. Baca Ultrasonik (Jarak)
    distance_cm = readUltrasonic();

    // 3. Baca IR (Deteksi Objek)
    ir_state = digitalRead(IR_PIN); // HIGH = Tidak Terdeteksi / LOW = Terdeteksi

    // -----------------------------------------------------
    // B. TAMPILKAN DATA DI SERIAL MONITOR 
    // -----------------------------------------------------
    Serial.println("========================================");
    Serial.print(" STATUS SENSOR (REAL-TIME) ");
    
    // Cek koneksi WiFi untuk laporan
    if(WiFi.status() == WL_CONNECTED){
        Serial.println("(WiFi Connected)");
    } else {
        Serial.println("(WiFi Disconnected)");
    }
    Serial.println("----------------------------------------");

    Serial.print("1. Suhu: ");
    Serial.print(t);
    Serial.print(" °C | Kelembaban: ");
    Serial.print(h);
    Serial.println(" %");

    Serial.print("2. Jarak: ");
    Serial.print(distance_cm);
    Serial.println(" cm");

    Serial.print("3. Status IR (GPIO 25): ");
    if (ir_state == HIGH) {
        Serial.println("Tidak Terdeteksi");
    } else {
        Serial.println("Objek Terdeteksi! (PENTING: Nilai LOW)");
    }
    Serial.println("========================================");

    // -----------------------------------------------------
    // C. PENGIRIMAN DATA KE CLOUD (Bagian ini Dihapus)
    // -----------------------------------------------------
    
    // Hanya cek koneksi WiFi (jika terputus, coba sambungkan lagi)
    if(WiFi.status() != WL_CONNECTED){
        Serial.println("Koneksi WiFi terputus. Menyambungkan kembali...");
        setup_wifi();
    }
    
    // Jeda antar pembacaan data 
    delay(2000); // 2 detik jeda agar data di monitor mudah dibaca
}