#ifndef DONATELLO_V1_H
#define DONATELLO_V1_H

#include <Arduino.h>

class Donatello {
  public:
    Donatello();

    // Tüm donanım pinlerini başlatır ve motorları durdurur
    void begin();

    // Motor kontrolü (-255 ile +255 arası, PID uyumlu — DRV8874 PH/EN modu)
    // M1 (PWM=D5, DIR=D6) = Sol Motor | M2 (PWM=D10, DIR=D9) = Sağ Motor
    void setMotor(int solHiz, int sagHiz);
    void ileri(uint8_t hiz);
    void geri(uint8_t hiz);
    void solaDon(uint8_t hiz);
    void sagaDon(uint8_t hiz);
    void dur();
    void fren(); // DRV8874 PH/EN modunda aktif fren (EN=LOW)

    // Harici durum LED'i (D4)
    void ledYak();
    void ledSondur();

    // Buzzer (D3 - hem pasif hem aktif buzzer destekli)
    void buzzerCal(uint16_t frekans, uint16_t sure); // Pasif buzzer (Hz, ms)
    void buzzerSustur();
    void buzzerAc();                                 // Aktif buzzer
    void buzzerKapat();
    void bip(uint16_t sureMs);                       // Aktif buzzer süreli bip

    // Başlatma butonu (D7) ve IR başlatma kumandası (D8)
    bool butonBasildiMi();
    bool kumandaAktifMi();

    // 3-bit Taktik DIP Switch (D11, D12, D13) -> 0..7 arası değer
    uint8_t taktikOku();

    // 9'lu sensör bloğu okuma (A6 ve A7 için dijital okumada otomatik analog eşik uygulanır)
    bool dijitalSensorOku(uint8_t pin);
    uint16_t analogSensorOku(uint8_t pin);

    // Donanım pin sabitleri (RD_RCUv01 şematiğine göre)
    static const uint8_t SENS1 = 2;   // D2 (J6 Pin 9 - INT0)
    static const uint8_t SENS2 = A0;  // A0 (J6 Pin 8)
    static const uint8_t SENS3 = A1;  // A1 (J6 Pin 7)
    static const uint8_t SENS4 = A2;  // A2 (J6 Pin 6)
    static const uint8_t SENS5 = A3;  // A3 (J6 Pin 5)
    static const uint8_t SENS6 = A4;  // A4 (J6 Pin 4)
    static const uint8_t SENS7 = A5;  // A5 (J6 Pin 3)
    static const uint8_t SENS8 = A6;  // A6 (J6 Pin 2 - analog-only)
    static const uint8_t SENS9 = A7;  // A7 (J6 Pin 1 - analog-only)

    static const uint8_t BUZZER_PIN   = 3; // D3 (BZ1)
    static const uint8_t LED_PIN      = 4; // D4 (LED_D)
    static const uint8_t BUTON_PIN    = 7; // D7 (SW2 START)
    static const uint8_t IR_START_PIN = 8; // D8 (J5 IR_Kum)

  private:
    // DRV8874 PH/EN Motor Pinleri (PMODE = GND)
    const uint8_t _m1_pwm = 5;   // PWM1 (U2 EN/IN1)
    const uint8_t _m1_dir = 6;   // DIR1 (U2 PH/IN2)
    const uint8_t _m2_pwm = 10;  // PWM2 (U3 EN/IN1)
    const uint8_t _m2_dir = 9;   // DIR2 (U3 PH/IN2)

    // 3-bit DIP Switch (SW3 - harici 10K pull-up, ON = LOW)
    const uint8_t _dip1 = 11;    // Bit 0
    const uint8_t _dip2 = 12;    // Bit 1
    const uint8_t _dip3 = 13;    // Bit 2

    void motorSur(uint8_t pinPWM, uint8_t pinDIR, int hiz);
};

// Kütüphane adıyla da nesne tanımlayabilmek için takma ad
typedef Donatello Donatello_v1;

#endif
