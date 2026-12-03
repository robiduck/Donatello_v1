// ---------------------------------------------------------
// DONATELLO_V1 - DONANIM TANI VE TEST KODU
// ---------------------------------------------------------

#include <Donatello_v1.h>

Donatello robot;

unsigned long sonYazdirma = 0;

void setup() {
  Serial.begin(115200);
  Serial.println("========================================");
  Serial.println("--- DONATELLO v1 DONANIM TESTI ---");
  Serial.println("========================================");

  robot.begin();

  // Acilis buzzer sinyali (pasif buzzer icin tone kullanir)
  robot.buzzerCal(1500, 150);
  delay(200);
  robot.buzzerCal(2000, 200);
  delay(250);

  Serial.println("Motor testi icin START butonuna (D7) basin.");
  Serial.println("----------------------------------------");
}

void loop() {
  if (robot.butonBasildiMi()) {
    motorTesti();
  }

  if (millis() - sonYazdirma > 500) {
    sonYazdirma = millis();

    static bool ledDurum = false;
    ledDurum = !ledDurum;
    if (ledDurum) robot.ledYak();
    else robot.ledSondur();

    uint8_t taktik = robot.taktikOku();
    bool kumanda   = robot.kumandaAktifMi();

    bool s1 = robot.dijitalSensorOku(Donatello::SENS1); // D2
    bool s2 = robot.dijitalSensorOku(Donatello::SENS2); // A0
    bool s3 = robot.dijitalSensorOku(Donatello::SENS3); // A1
    bool s4 = robot.dijitalSensorOku(Donatello::SENS4); // A2
    bool s5 = robot.dijitalSensorOku(Donatello::SENS5); // A3
    bool s6 = robot.dijitalSensorOku(Donatello::SENS6); // A4
    bool s7 = robot.dijitalSensorOku(Donatello::SENS7); // A5
    bool s8 = robot.dijitalSensorOku(Donatello::SENS8); // A6 (analog esikli)
    bool s9 = robot.dijitalSensorOku(Donatello::SENS9); // A7 (analog esikli)

    Serial.print("DIP(0-7):"); Serial.print(taktik);
    Serial.print(" | IR_START(D8):"); Serial.print(kumanda);
    Serial.print(" | SENS(D2,A0..A7):");
    Serial.print(s1); Serial.print("-");
    Serial.print(s2); Serial.print("-");
    Serial.print(s3); Serial.print("-");
    Serial.print(s4); Serial.print("-");
    Serial.print(s5); Serial.print("-");
    Serial.print(s6); Serial.print("-");
    Serial.print(s7); Serial.print("-");
    Serial.print(s8); Serial.print("-");
    Serial.println(s9);
  }
}

void motorTesti() {
  Serial.println("\n*** MOTOR TESTI BASLADI ***");
  robot.buzzerCal(1000, 150);
  delay(200);

  Serial.println("-> Sol Motor (M1: PWM=D5, DIR=D6) ILERI");
  robot.setMotor(180, 0);
  delay(1500);
  robot.dur();
  delay(400);

  Serial.println("-> Sag Motor (M2: PWM=D10, DIR=D9) ILERI");
  robot.setMotor(0, 180);
  delay(1500);
  robot.dur();
  delay(400);

  Serial.println("-> Cift Motor GERI");
  robot.setMotor(-150, -150);
  delay(1500);

  robot.fren();
  robot.buzzerCal(2200, 250);
  delay(500);
  Serial.println("*** MOTOR TESTI TAMAMLANDI ***\n");
}
