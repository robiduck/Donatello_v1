# Donatello_v1 — Robiduck Mini Sumo Robot Kontrol Kartı Kütüphanesi

**`Donatello_v1`**, Robiduck tarafından geliştirilen **Arduino Nano** ve çift **`DRV8874`** motor sürücülü Mini Sumo robot kontrol kartı (`RD_RCUv01`) için resmi Arduino kütüphanesidir.

---

## 1. Kurulum (Ekstra Board URL'si Gerekmez)

1. Arduino IDE'de **Araçlar → Kart → Arduino AVR Boards → Arduino Nano** seçin.
   - *(Yükleme sırasında `not in sync` hatası alırsanız **Araçlar → İşlemci (Processor) → ATmega328P (Old Bootloader)** seçin.)*
   - *(**Önemli:** `J4 BT` portunda Bluetooth modülü takılıysa kod yüklerken modülü sökün.)*
2. **Taslak → Library Ekle → Kütüphaneleri Yönet...** bölümünde **`Donatello_v1`** aratıp **Kur (Install)** butonuna basın.
3. Hazır örnekler için **Dosya → Örnekler → Donatello_v1** menüsünden:
   - **`Donanim_Test`** — Motor, buton, IR kumanda, 3-bit DIP switch ve 9 sensör testi
   - **`Mini_Sumo_Temel`** — Buton/IR başlatmalı, 3-bit taktikli mini sumo algoritması
   - **`Bluetooth_Kontrol`** — HC-05/HC-06 ile uzaktan sürüş

---

## 2. Fonksiyon Referansı

```cpp
#include <Donatello_v1.h>
Donatello robot; // Alternatif: Donatello_v1 robot;
```

### Motor Kontrolü (`DRV8874` — PH/EN Modu)
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.setMotor(solHiz, sagHiz)` | `M1 (PWM=D5, DIR=D6)` ve `M2 (PWM=D10, DIR=D9)` motorlarına `-255..+255` hız/yön verir. |
| `robot.ileri(hiz)` / `robot.geri(hiz)` | Her iki motoru `0–255` hızında ileri veya geri sürer. |
| `robot.solaDon(hiz)` / `robot.sagaDon(hiz)` | Kendi ekseninde sola veya sağa döndürür. |
| `robot.dur()` / `robot.fren()` | Motorları durdurur (`DRV8874` PH/EN modunda `EN=LOW` aktif frenleme yapar). |

### Arayüz, Buton, IR Kumanda ve DIP Switch
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.ledYak()` / `robot.ledSondur()` | Harici durum LED'ini (`D4`) yakar / söndürür. |
| `robot.buzzerCal(frekans, sure)` / `buzzerSustur()` | Pasif buzzer (`D3`) için frekanslı ses üretir / susturur. |
| `robot.bip(sureMs)` / `buzzerAc()` / `buzzerKapat()` | Aktif buzzer (`D3`) için doğrudan `HIGH/LOW` kontrolü. |
| `robot.butonBasildiMi()` | `SW2 START` butonuna (`D7`) basıldığında `true` döndürür. |
| `robot.kumandaAktifMi()` | `J5 IR_Kum` başlatma modülü (`D8`) aktifken `true` döndürür. |
| `robot.taktikOku()` | 3-bit DIP Switch (`D11, D12, D13`) değerini `0–7` arası döndürür. |

### 9'lu Sensör Bloğu (`D2`, `A0`–`A7`)
| Fonksiyon | Açıklama |
| :--- | :--- |
| `robot.dijitalSensorOku(pin)` | `Donatello::SENS1`–`SENS9` pinlerini dijital okur (`A6/A7` için otomatik `analogRead > 512` dönüşümü yapar). |
| `robot.analogSensorOku(pin)` | Analog sensör pinlerini (`A0`–`A7`) `0–1023` arası okur. |

---

## 3. Donanımsal Pin Haritası (`RD_RCUv01`)

| Donanım Bloğu | Arduino Nano Pini | Kütüphane Sabiti / Fonksiyonu | Açıklama |
| :--- | :--- | :--- | :--- |
| **Motor 1 (`J2 MOT1`)** | `D5` (PWM), `D6` (DIR) | `robot.setMotor()` | `U2 DRV8874` (PH/EN modu) |
| **Motor 2 (`J3 MOT2`)** | `D10` (PWM), `D9` (DIR) | `robot.setMotor()` | `U3 DRV8874` (PH/EN modu) |
| **Durum LED'i (`LED_D`)** | `D4` | `robot.ledYak()` / `ledSondur()` | Harici kırmızı LED (`1K`) |
| **Buzzer (`BZ1`)** | `D3` (PWM) | `robot.buzzerCal()` / `bip()` | `BC817` sürücülü buzzer |
| **Başlatma Butonu (`SW2`)** | `D7` | `robot.butonBasildiMi()` | Harici `10K` pull-up (`ON=LOW`) |
| **IR Başlatma (`J5`)** | `D8` | `robot.kumandaAktifMi()` | MEB / Japonya IR kumanda girişi |
| **3-Bit DIP Switch (`SW3`)** | `D11`, `D12`, `D13` | `robot.taktikOku()` | `10K` pull-up, `0–7` arası 8 taktik |
| **Sensör Bloğu (`J6`)** | `D2`, `A0`–`A7` | `Donatello::SENS1`–`SENS9` | 9 sensör (`D2=INT0`, `A6/A7` analog) |
| **Bluetooth (`J4 BT`)** | `D0` (RX), `D1` (TX) | `Serial` | Donanımsal UART (`VCC, GND, RX, TX`) |
