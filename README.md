# Sistem Pendeteksi Kebocoran Gas LPG dengan Sensor MQ-6 dan ESP32

Proyek ini merupakan implementasi sistem deteksi dini kebocoran gas LPG menggunakan mikrokontroler **ESP32** dan sensor gas **MQ-6**. Sistem memberikan peringatan secara **real-time** melalui kombinasi **LCD I2C**, **buzzer**, dan **LED indikator** (hijau untuk aman, merah untuk bahaya).

> Project Akhir Mata Kuliah Mikroprosesor dan Mikrokontroler (CCE61307) — Universitas Brawijaya, Semester Ganjil 2025/2026.

---

## 1. Latar Belakang

Kebocoran gas LPG merupakan salah satu penyebab utama kebakaran dan ledakan, terutama di rumah tangga, dapur, laboratorium, dan industri kecil. Gas LPG sulit dideteksi secara langsung oleh manusia karena cepat menyebar tanpa disadari. Sistem ini hadir sebagai solusi sederhana, murah, dan efektif untuk mendeteksi kebocoran gas sejak dini sehingga risiko kecelakaan dapat diminimalkan.

## 2. Tujuan

- Mendeteksi kebocoran gas LPG secara dini menggunakan sensor MQ-6.
- Menampilkan nilai konsentrasi gas dan status keamanan secara real-time melalui LCD I2C.
- Memberikan peringatan otomatis melalui buzzer dan LED ketika kadar gas melebihi ambang batas.
- Meningkatkan keamanan lingkungan rumah, dapur, laboratorium, atau ruang industri yang menggunakan LPG.

## 3. Komponen yang Digunakan

| No | Komponen            | Fungsi                                                  |
|----|---------------------|----------------------------------------------------------|
| 1  | ESP32 Dev Kit       | Pusat pemrosesan data dan kontrol seluruh sistem          |
| 2  | Sensor Gas MQ-6     | Mendeteksi konsentrasi gas LPG/propana/butana di udara    |
| 3  | LCD I2C 16x2 (0x27) | Menampilkan status sistem dan nilai konsentrasi gas       |
| 4  | Buzzer              | Alarm suara saat gas terdeteksi                           |
| 5  | LED Hijau           | Indikator kondisi aman                                    |
| 6  | LED Merah           | Indikator kondisi bahaya                                  |
| 7  | Resistor 220 Ω      | Pembatas arus untuk LED                                   |
| 8  | Breadboard & Jumper | Media perakitan rangkaian                                 |

## 4. Konfigurasi Pin

| Komponen             | Pin ESP32 | Keterangan                    |
|----------------------|-----------|--------------------------------|
| MQ-6 Digital Output  | GPIO 14   | Input digital (HIGH/LOW)        |
| MQ-6 Analog Output   | GPIO 32   | Input analog (ADC, 0–4095)      |
| Buzzer               | GPIO 13   | Output (alarm suara)            |
| LED Merah            | GPIO 26   | Output (indikator bahaya)       |
| LED Hijau            | GPIO 25   | Output (indikator aman)         |
| LCD I2C              | SDA/SCL   | Default I2C ESP32 (GPIO21/22)   |

## 5. Cara Kerja Sistem

1. **Inisialisasi** — ESP32, komunikasi serial, sensor MQ-6, dan LCD I2C diinisialisasi. LED hijau menyala sebagai kondisi awal "aman".
2. **Pembacaan sensor** — Sistem membaca dua jenis output dari MQ-6 secara terus-menerus:
   - Output digital (`MQ6_DO_PIN`) → bernilai HIGH jika konsentrasi gas melewati ambang batas yang diatur potensiometer pada modul sensor.
   - Output analog (`MQ6_AO_PIN`) → nilai 0–4095 yang sebanding dengan konsentrasi gas.
3. **Konversi & perbandingan** — Nilai analog dibandingkan dengan `analogThreshold` (default `2000`). Jika nilai analog melebihi threshold, dianggap sebagai indikasi bahaya tambahan (`analogToDigital = 1`).
4. **Pengambilan keputusan**:
   - **Jika** `doStatus == HIGH` **atau** `analogToDigital == 1` → status **BAHAYA**.
   - **Jika tidak** → status **AMAN**.
5. **Output**:
   - **Kondisi BAHAYA**: Buzzer menyala, LED merah menyala, LED hijau mati, LCD menampilkan `"Gas Terdeteksi!"` beserta nilai konsentrasi.
   - **Kondisi AMAN**: Buzzer mati, LED hijau menyala, LED merah mati, LCD menampilkan `"Status: Aman"` dan konsentrasi `0`.
6. Data juga dikirim ke **Serial Monitor** (baud rate 115200) untuk keperluan debugging, lalu sistem mengulang pembacaan setiap 300 ms.

### Diagram Alur Sistem

```mermaid
flowchart TD
    A([Mulai]) --> B[Inisialisasi ESP32 & Serial]
    B --> C[Inisialisasi Sensor MQ-6]
    C --> D[Inisialisasi LCD I2C]
    D --> E[Membaca data analog & digital sensor]
    E --> F{Nilai analog > threshold\natau output digital HIGH?}
    F -- Ya --> G["Status: BAHAYA<br/>LED Merah ON, Buzzer ON<br/>LCD: Gas Terdeteksi! + nilai konsentrasi"]
    F -- Tidak --> H["Status: AMAN<br/>LED Hijau ON, Buzzer OFF<br/>LCD: Status Aman, Konsentrasi 0"]
    G --> I[Delay 300 ms]
    H --> I
    I --> E
```

### Diagram Hubungan Komponen

```mermaid
flowchart LR
    MQ6["Sensor Gas MQ-6\n(Analog + Digital Out)"] -->|GPIO32 / GPIO14| ESP32[ESP32 Dev Kit]
    ESP32 -->|I2C SDA/SCL| LCD["LCD I2C 16x2"]
    ESP32 -->|GPIO13| BUZZER[Buzzer]
    ESP32 -->|GPIO26| LEDM["LED Merah - Bahaya"]
    ESP32 -->|GPIO25| LEDH["LED Hijau - Aman"]
```

## 6. Logika Threshold

Sistem menggunakan satu nilai ambang batas yang dapat disesuaikan sesuai kebutuhan:

```cpp
int analogThreshold = 2000; // rentang nilai ADC ESP32: 0 - 4095
```

- Nilai **di bawah 2000** dianggap kondisi udara normal (aman).
- Nilai **di atas 2000** atau output digital sensor HIGH dianggap indikasi kebocoran gas (bahaya).

Nilai threshold ini bisa dikalibrasi ulang sesuai sensitivitas sensor dan kondisi lingkungan tempat alat dipasang.

## 7. Hasil Pengujian

| Percobaan | Kondisi                                | Nilai Gas (ADC) | Status |
|-----------|------------------------------------------|------------------|--------|
| 1         | Gas korek api dinyalakan dekat sensor MQ-6 | ~2000–4095       | BAHAYA |
| 2         | Tanpa sumber gas (kondisi normal)       | 0–~200           | AMAN   |

Pada pengujian, sistem berhasil:
- Membedakan kondisi normal dan kondisi terdapat gas dengan akurat.
- Memberikan respons real-time melalui LCD, LED, dan buzzer.
- Menampilkan log pembacaan sensor di Serial Monitor untuk verifikasi.

## 8. Library yang Dibutuhkan (Arduino IDE)

Pasang library berikut melalui *Library Manager*:

- `Wire.h` (bawaan Arduino/ESP32)
- `LiquidCrystal_I2C` — untuk komunikasi LCD via I2C

## 9. Cara Penggunaan

1. Rangkai komponen sesuai tabel **Konfigurasi Pin** di atas.
2. Buka file [`gas_leak_detector.ino`](./gas_leak_detector.ino) di Arduino IDE.
3. Pilih board **ESP32 Dev Module** dan port COM yang sesuai.
4. Sesuaikan alamat I2C LCD (default `0x27`) jika diperlukan — gunakan I2C scanner bila LCD tidak terdeteksi.
5. Upload program ke ESP32.
6. Buka Serial Monitor (baud rate `115200`) untuk memantau nilai pembacaan sensor secara langsung.

## 10. Pengembangan Lebih Lanjut

- Integrasi dengan **WiFi/IoT** (mis. notifikasi ke aplikasi mobile, Telegram, atau dashboard cloud) memanfaatkan modul WiFi bawaan ESP32.
- Konversi nilai ADC menjadi satuan **ppm** menggunakan kurva kalibrasi datasheet MQ-6.
- Penambahan **relay** untuk otomatis mematikan katup gas atau menyalakan exhaust fan saat kebocoran terdeteksi.
- Logging data ke **microSD** atau **cloud database** untuk analisis historis.

## 11. Anggota Kelompok

| Nama                       | NIM             |
|----------------------------|-----------------|
| Dennis William Situmorang  | 245150307111022 |
| Christo Alfredo Sitorus    | 245150300111022 |
| Jhons Janner Samuel S.     | 245150301111009 |

## 12. Daftar Pustaka

- Cameron, N. (2021). *Electronics Projects with the ESP8266 and ESP32: Building Web Pages, Applications, and WiFi Enabled Devices*. Apress.
- Datasheet ESP32S / ESP32.
- Hendry, I. (n.d.). *ESP32 Development Using the Arduino IDE*.
- Zailani, N. F. B., & Othman, N. Z. B. (2024). *Getting Started with Arduino and ESP32: A Beginner's Guide with Wokwi*. Politeknik Mersing.

---

*Dirancang dan disimulasikan menggunakan [Wokwi](https://wokwi.com).*
