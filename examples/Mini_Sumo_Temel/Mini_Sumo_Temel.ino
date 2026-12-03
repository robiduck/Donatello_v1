// ---------------------------------------------------------
// DONATELLO_V1 - TEMEL MINI SUMO ALGORITMASI
// - Buton (D7) veya IR Baslatma Kumandasi (D8) ile baslar
// - 3-bit DIP Switch (0-7) ile acilis taktigi secilir
// - Alt cizgi sensorleri: SENS8 (A6), SENS9 (A7)
// - Rakip sensorleri: SENS1 (D2), SENS2 (A0), SENS3 (A1), SENS4 (A2)
// ---------------------------------------------------------

#include <Donatello_v1.h>

Donatello robot;

// Sensor lojik ayarlari (donaniminiza gore duzenleyin)
const uint16_t CIZGI_ESIK = 400; // Beyaz cizgide analog deger esik altina duserse (<)
const bool RAKIP_VAR = false;    // MZ80 / NPN sensorler genelde cisim gorunce LOW (false) verir
const bool IR_KUMANDA_KULLAN = false; // MEB/Japonya IR modulu takiliysa true yapin

void setup() {
  robot.begin();

  if (IR_KUMANDA_KULLAN) {
    // IR baslatma kumandasindan START sinyali gelene kadar bekle
    while (!robot.kumandaAktifMi()) {
      robot.ledYak(); delay(100);
      robot.ledSondur(); delay(100);
    }
  } else {
    // Butona basildiktan sonra resmi 5 saniye bekleme
    while (!robot.butonBasildiMi()) {
      robot.ledYak(); delay(100);
      robot.ledSondur(); delay(100);
    }
    robot.ledYak();
    for (int i = 0; i < 5; i++) {
      robot.buzzerCal(1500, 120);
      delay(1000);
    }
  }
  robot.ledSondur();
}

void loop() {
  // IR kumanda aktifse ve hakem STOP bastiysa aninda dur
  if (IR_KUMANDA_KULLAN && !robot.kumandaAktifMi()) {
    robot.fren();
    return;
  }

  // 1. ONCELIK: CIZGIDEN KACIS (A6 ve A7 analog okuma)
  bool solCizgi = (robot.analogSensorOku(Donatello::SENS8) < CIZGI_ESIK);
  bool sagCizgi = (robot.analogSensorOku(Donatello::SENS9) < CIZGI_ESIK);

  if (solCizgi && sagCizgi) {
    robot.setMotor(-255, -255); delay(200);
    robot.setMotor(-220, 220);  delay(180);
    return;
  } else if (solCizgi) {
    robot.setMotor(-200, -255); delay(180);
    robot.setMotor(220, -220);  delay(140);
    return;
  } else if (sagCizgi) {
    robot.setMotor(-255, -200); delay(180);
    robot.setMotor(-220, 220);  delay(140);
    return;
  }

  // 2. ONCELIK: RAKIP TAKIP VE SALDIRI
  bool onSol  = (robot.dijitalSensorOku(Donatello::SENS2) == RAKIP_VAR);
  bool onSag  = (robot.dijitalSensorOku(Donatello::SENS3) == RAKIP_VAR);
  bool yanSol = (robot.dijitalSensorOku(Donatello::SENS1) == RAKIP_VAR);
  bool yanSag = (robot.dijitalSensorOku(Donatello::SENS4) == RAKIP_VAR);

  if (onSol && onSag) {
    robot.setMotor(255, 255); // Tam onumuzde: tam guc hucum
  } else if (onSol) {
    robot.setMotor(110, 255);
  } else if (onSag) {
    robot.setMotor(255, 110);
  } else if (yanSol) {
    robot.setMotor(-200, 200); delay(80);
  } else if (yanSag) {
    robot.setMotor(200, -200); delay(80);
  } else {
    // 3. ONCELIK: DIP SWITCH TAKTIGINE GORE ARAMA
    switch (robot.taktikOku()) {
      case 1:  robot.setMotor(120, -120); break; // Saga yavas tarama
      case 2:  robot.setMotor(-120, 120); break; // Sola yavas tarama
      case 3:  robot.setMotor(200, 120);  break; // Genis kavisli arama
      default: robot.setMotor(150, 150);  break; // Direkt ileri arama
    }
  }
}
