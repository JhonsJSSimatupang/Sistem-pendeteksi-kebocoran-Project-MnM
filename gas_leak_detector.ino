/*
 * ===================================================================
 *  SISTEM PENDETEKSI KEBOCORAN GAS LPG MENGGUNAKAN SENSOR MQ-6
 *  Mikroprosesor & Mikrokontroler - Universitas Brawijaya
 * ===================================================================
 *
 *  Komponen:
 *  - ESP32 Dev Kit
 *  - Sensor Gas MQ-6 (Analog Output -> GPIO32, Digital Output -> GPIO14)
 *  - LCD I2C 16x2 (alamat 0x27)
 *  - Buzzer (GPIO13)
 *  - LED Merah (GPIO26) - indikator bahaya
 *  - LED Hijau (GPIO25) - indikator aman
 *
 *  Cara kerja singkat:
 *  1. ESP32 membaca nilai analog (0-4095) dan digital dari sensor MQ-6.
 *  2. Nilai analog dibandingkan dengan threshold (default: 2000).
 *  3. Jika nilai analog > threshold ATAU output digital HIGH,
 *     sistem dianggap "BAHAYA" -> LED merah & buzzer menyala,
 *     LCD menampilkan "Gas Terdeteksi!" beserta nilai konsentrasi.
 *  4. Jika tidak, sistem dalam kondisi "AMAN" -> LED hijau menyala,
 *     buzzer mati, LCD menampilkan "Status: Aman".
 *  5. Data juga dikirim ke Serial Monitor untuk keperluan debugging.
 * ===================================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

// ---------------------- Pin Definitions ----------------------
#define MQ6_DO_PIN   14   // Digital Output MQ-6
#define MQ6_AO_PIN   32   // Analog Output MQ-6 (ADC)
#define BUZZER_PIN   13   // Buzzer
#define LED_MERAH    26   // LED bahaya (merah)
#define LED_HIJAU    25   // LED aman (hijau)

// ---------------------- Threshold ----------------------
int analogThreshold = 2000; // Batas ambang nilai ADC (0-4095)

void setup() {
  Serial.begin(115200);

  pinMode(MQ6_DO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  pinMode(LED_MERAH, OUTPUT);
  pinMode(LED_HIJAU, OUTPUT);

  digitalWrite(LED_MERAH, LOW);
  digitalWrite(LED_HIJAU, HIGH); // kondisi awal: aman

  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(" Sistem Deteksi ");
  lcd.setCursor(0, 1);
  lcd.print("    Memulai...  ");
  delay(2000);
  lcd.clear();
}

void loop() {
  int doStatus = digitalRead(MQ6_DO_PIN);
  int analogValue = analogRead(MQ6_AO_PIN);
  int analogToDigital = (analogValue > analogThreshold) ? 1 : 0;

  Serial.print("Analog: ");
  Serial.print(analogValue);
  Serial.print(" | Converted Digital: ");
  Serial.println(analogToDigital);

  // --- LOGIKA GAS TERDETEKSI ---
  if (doStatus == HIGH || analogToDigital == 1) {
    digitalWrite(BUZZER_PIN, HIGH);
    digitalWrite(LED_MERAH, HIGH);
    digitalWrite(LED_HIJAU, LOW);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Gas Terdeteksi!");
    lcd.setCursor(0, 1);
    lcd.print("Konsentrasi:");
    lcd.print(analogValue);
    lcd.print(" ");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
    digitalWrite(LED_MERAH, LOW);
    digitalWrite(LED_HIJAU, HIGH);

    lcd.clear();
    lcd.setCursor(0, 0);
    lcd.print("Status: Aman");
    lcd.setCursor(0, 1);
    lcd.print("Konsentrasi: 0 ");
  }

  delay(300);
}
