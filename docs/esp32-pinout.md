# ESP32-S3 — rozpis wyprowadzeń (plantLamp)

Bez PCA9685/I2C — wszystko bezpośrednio z GPIO (patrz `src/main.cpp`, stałe `kChannelPins`,
`kPinOneWire`, `kPinCoverFan`, `kPinTempFan`).

| GPIO | Funkcja | Kierunek | Szczegóły |
|---|---|---|---|
| 6 | Kanał1 (PWM LED) | wyjście, LEDC | ⌀1000Hz, 12-bit (0-4095), do wejścia dimming drivera 1 |
| 7 | Kanał2 (PWM LED) | wyjście, LEDC | jw., driver 2 |
| 8 | Kanał3 (PWM LED) | wyjście, LEDC | jw., driver 3 |
| 9 | Kanał4 (PWM LED) | wyjście, LEDC | jw., driver 4 |
| 10 | Kanał5 (PWM LED) | wyjście, LEDC | jw., driver 5 |
| 3 | OneWire (DS18B20) | wejście/wyjście (1-Wire) | czujnik temperatury radiatora; wymaga rezystora pull-up ~4,7kΩ do 3,3V |
| 4 | Wentylator obudowy/pokrywy | wyjście, PWM (analogWrite, 8-bit) | sterowanie prędkością, osobny od wentylatora termicznego |
| 5 | Wentylator termiczny | wyjście, ON/OFF (digitalWrite) | załączany progiem `fanTempThreshold`/`emergencyTempThreshold` |
| 19 | USB D- | zarezerwowane | natywne USB-CDC (`ARDUINO_USB_MODE=1`), nie używać do niczego innego |
| 20 | USB D+ | zarezerwowane | jw. |
| 1, 2 | wolne | — | dawne SDA/SCL z czasów PCA9685, teraz nieużywane — zapas pod przyszłą rozbudowę (np. wyświetlacz I2C) |

## Uwagi

- **Poziom logiczny: 3,3V.** Przy podłączaniu wejścia dimming PWM driverów LD48AJTA (kanały 6-10)
  zweryfikuj próg napięcia wejścia dimming względem 3,3V — zgłoszone wcześniej jako do sprawdzenia.
- **GPIO3 to pin strapping na ESP32-S3** (sampling przy starcie) — OneWire z typowym pull-up 4,7kΩ
  to na tyle słabe obciążenie, że zwykle nie koliduje z samplingiem; to standardowe podejście w wielu
  projektach ESP32-S3 + DS18B20, nie nowy problem w tym projekcie.
- Piny 6-10 i 3/4/5 dobrane z bezpiecznego zakresu 1-18, działającego niezależnie od wariantu
  flash/PSRAM modułu S3 (unikamy zakresu 26-37 używanego przez oktalny PSRAM w niektórych wariantach).
