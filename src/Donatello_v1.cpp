#include "Donatello_v1.h"

Donatello::Donatello() {
}

void Donatello::begin() {
  pinMode(_m1_pwm, OUTPUT);
  pinMode(_m1_dir, OUTPUT);
  pinMode(_m2_pwm, OUTPUT);
  pinMode(_m2_dir, OUTPUT);

  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);

  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  // Harici 10K pull-up'lı girişler
  pinMode(BUTON_PIN, INPUT);
  pinMode(IR_START_PIN, INPUT);
  pinMode(_dip1, INPUT);
  pinMode(_dip2, INPUT);
  pinMode(_dip3, INPUT);

  // Dijital destekli sensör pinleri (A6 ve A7 yalnızca analogdur)
  pinMode(SENS1, INPUT);
  pinMode(SENS2, INPUT);
  pinMode(SENS3, INPUT);
  pinMode(SENS4, INPUT);
  pinMode(SENS5, INPUT);
  pinMode(SENS6, INPUT);
  pinMode(SENS7, INPUT);

  dur();
}

// ==========================================
// MOTOR KONTROLÜ (DRV8874 PH/EN MODU)
// ==========================================
void Donatello::motorSur(uint8_t pinPWM, uint8_t pinDIR, int hiz) {
  if (hiz > 255) hiz = 255;
  if (hiz < -255) hiz = -255;

  if (hiz > 0) {
    digitalWrite(pinDIR, HIGH);
    analogWrite(pinPWM, hiz);
  } else if (hiz < 0) {
    digitalWrite(pinDIR, LOW);
    analogWrite(pinPWM, -hiz);
  } else {
    analogWrite(pinPWM, 0);
    digitalWrite(pinPWM, LOW);
  }
}

void Donatello::setMotor(int solHiz, int sagHiz) {
  motorSur(_m1_pwm, _m1_dir, solHiz);
  motorSur(_m2_pwm, _m2_dir, sagHiz);
}

void Donatello::ileri(uint8_t hiz)   { setMotor(hiz, hiz); }
void Donatello::geri(uint8_t hiz)    { setMotor(-hiz, -hiz); }
void Donatello::solaDon(uint8_t hiz) { setMotor(-hiz, hiz); }
void Donatello::sagaDon(uint8_t hiz) { setMotor(hiz, -hiz); }

void Donatello::dur() {
  analogWrite(_m1_pwm, 0);
  digitalWrite(_m1_pwm, LOW);
  analogWrite(_m2_pwm, 0);
  digitalWrite(_m2_pwm, LOW);
}

void Donatello::fren() {
  // DRV8874 PH/EN modunda EN=LOW (PWM=0) düşük taraf aktif frenleme uygular
  dur();
}

// ==========================================
// ARAYÜZ VE GERİ BİLDİRİM
// ==========================================
void Donatello::ledYak()    { digitalWrite(LED_PIN, HIGH); }
void Donatello::ledSondur() { digitalWrite(LED_PIN, LOW); }

void Donatello::buzzerCal(uint16_t frekans, uint16_t sure) {
  tone(BUZZER_PIN, frekans, sure);
}

void Donatello::buzzerSustur() {
  noTone(BUZZER_PIN);
  digitalWrite(BUZZER_PIN, LOW);
}

void Donatello::buzzerAc() {
  digitalWrite(BUZZER_PIN, HIGH);
}

void Donatello::buzzerKapat() {
  digitalWrite(BUZZER_PIN, LOW);
}

void Donatello::bip(uint16_t sureMs) {
  buzzerAc();
  delay(sureMs);
  buzzerKapat();
}

// ==========================================
// GİRİŞLER VE SENSÖRLER
// ==========================================
bool Donatello::butonBasildiMi() {
  return digitalRead(BUTON_PIN) == LOW;
}

bool Donatello::kumandaAktifMi() {
  return digitalRead(IR_START_PIN) == HIGH;
}

uint8_t Donatello::taktikOku() {
  uint8_t deger = 0;
  if (digitalRead(_dip1) == LOW) deger |= 1;
  if (digitalRead(_dip2) == LOW) deger |= 2;
  if (digitalRead(_dip3) == LOW) deger |= 4;
  return deger;
}

bool Donatello::dijitalSensorOku(uint8_t pin) {
  // Arduino Nano (ATmega328P) üzerinde A6 ve A7 yalnızca analog okunabilir
  if (pin == A6 || pin == A7) {
    return analogRead(pin) > 512;
  }
  return digitalRead(pin);
}

uint16_t Donatello::analogSensorOku(uint8_t pin) {
  return analogRead(pin);
}
