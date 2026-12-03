// ---------------------------------------------------------
// DONATELLO_V1 - BLUETOOTH (HC-05 / HC-06) ROBOT KONTROLU
// NOT: Kodu yuklerken J4 Bluetooth modulunu sokun!
//   F: Ileri | B: Geri | L: Sol | R: Sag | S: Dur
//   V/v: Buzzer | 0-9: Hiz ayari
// ---------------------------------------------------------

#include <Donatello_v1.h>

Donatello robot;

uint8_t hiz = 200;

void setup() {
  Serial.begin(9600);
  robot.begin();
}

void loop() {
  if (!Serial.available()) return;

  char komut = Serial.read();

  switch (komut) {
    case 'F': robot.ileri(hiz);   break;
    case 'B': robot.geri(hiz);    break;
    case 'L': robot.solaDon(hiz); break;
    case 'R': robot.sagaDon(hiz); break;
    case 'S': robot.dur();        break;
    case 'V': robot.buzzerCal(1800, 200); break;
    case 'v': robot.buzzerSustur();       break;
    case '0': hiz = 0;   break;
    case '1': hiz = 80;  break;
    case '2': hiz = 100; break;
    case '3': hiz = 120; break;
    case '4': hiz = 140; break;
    case '5': hiz = 160; break;
    case '6': hiz = 180; break;
    case '7': hiz = 200; break;
    case '8': hiz = 225; break;
    case '9': hiz = 255; break;
    default: break;
  }
}
