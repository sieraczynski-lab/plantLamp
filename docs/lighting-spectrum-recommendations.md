# Spektrum LED - zbiornik słodkowodny high-tech (CO2 + carpet)

Ustalone 2026-09-10 dla nowej lampy zastępującej uszkodzoną oryginalną. Zbiornik: 200cm
długości (~160cm realnie do oświetlenia po odjęciu strefy komina 25x15), 60cm głębokości
(światło musi przebić 60cm słupa wody do dna), CO2 + rośliny carpet + czerwone.

## Sprzęt

- 5x płytka PCB, każda z padami 10s2p (10 diod w szeregu x 2 stringi równolegle = 20 LED/płytkę)
- Diody 3W, radiator 180x16,5x3,5cm (aluminium), obudowa z otworami wentylacyjnymi (bierna,
  ale przy ~210W całkowitej mocy warto dołożyć wymuszony przepływ - patrz sekcja Chłodzenie)
- Zasilacz 36V / 8A / 300W
- Sterowanie: ESP32-S3, 5 niezależnych kanałów PWM bezpośrednio z GPIO (bez PCA9685/I2C,
  patrz `kChannelPins` w `main.cpp`) -> 5 driverów buck constant-current (np. LD48AJTA,
  wariant wejścia 6-50V pod 36V zasilacz - do zbudowania/zakupu)

## Skład LED na jeden string (10 pozycji), identyczny na obu stringach każdej płytki

| Typ | Ilość | Uwagi przy zakupie |
|---|---|---|
| Full Spectrum 2 | 3 | CRI ≥ 90 |
| Full Spectrum 4 | 3 | dominanta - CRI ≥ 90 |
| Czerwony 660nm | 2 | deep red, pik fotosyntezy + wybarwienie czerwonych roślin |
| Niebieski 450nm | 2 | royal blue, dopalacz - biele i tak mają sporo niebieskiego w widmie |

Rozłożenie w stringu (rozproszone, nie grupowane, żeby uniknąć widocznych pasm koloru):

```
Układ (W2=Full Spectrum 2, W4=Full Spectrum 4, R=Deep Red 660nm, B=Royal Blue)

Rząd 1:  W2   R    W4   B    W2
Rząd 2:  W4   B    W2   R    W4
Rząd 3:  W2   R    W4   B    W2
Rząd 4:  W4   B    W2   R    W4
```

Wszystkie 5 płytek mają identyczny skład - to nie jest podział na kanały spektralne (jak w
reefLamp), tylko 5 identycznych paneli sterowanych niezależnie dla elastyczności (np. przyszły
efekt chmur/burzy, ew. różne krzywe dnia/nocy).

## Elektryka

- Suma Vf jednego stringu (10 diod, ten skład) ≈ 29-30V przy ~700mA
- Prąd na kanał (2 stringi równolegle): ~1,4A → ~42W/kanał → **~210W razem** (5 kanałów)
- Pobór z zasilacza 36V/8A przez buck CC drivery (~90% spr.): ~6,5-7A - mieści się w budżecie,
  ale bez dużego zapasu (nie dokładać kolejnych obciążeń na tę samą szynę 36V)
- Nie podłączać LED bezpośrednio do zasilacza - każdy kanał potrzebuje własnego drivera
  constant-current (np. LD48AJTA, wariant wejścia 6-50V), sterowanego PWM bezpośrednio
  z GPIO ESP32 (bez PCA9685 - patrz `kChannelPins`/`ledcAttach` w `main.cpp`)

## Chłodzenie

~210W ciepła na radiatorze z tylko bierną wentylacją obudowy to granica bezpieczeństwa.
Rekomendacja: 2-3 cienkie wentylatory (40-60mm) przy szczelinach, najlepiej sterowane
termostatycznie (NTC/DS18B20 na radiatorze + MOSFET + próg bezpieczeństwa przycinający
jasność przy przegrzaniu - firmware już ma tę architekturę z reefLamp, `fanTempThreshold`
/ `emergencyTempThreshold` w `config_manager.h`).

## Harmonogram startowy

Wszystkie 5 kanałów: 70% jasności, 10:00-20:00, przejście 30 min (patrz
`ConfigManager::setDefaults` w `src/config_manager.cpp`). 70% zamiast 100% to świadomie
ostrożny start dla nowego, mocnego zestawu na świeżo uruchomionym zbiorniku CO2 - obserwować
1-2 tygodnie (glony vs wzrost roślin) i doregulować, analogicznie do procesu z reefLamp.

## Kalibracja mocy

Zmierzone 2026-10-12 na gotowym urządzeniu (zasilacz, wartości LED po odjęciu 7W standby):

| Jasność | Pomiar (cała lampa, 5 kanałów) | Na kanał |
|---|---|---|
| spoczynek | 7W (= `idlePowerW`) | - |
| 10% | 40W | 8,0W |
| 50% | 197W | 39,4W |
| 100% | 383W | 76,6W |

Model (`estimatePowerW()` w `main.cpp`) jest liniowy między punktami 0-10-50-100%. Pośrednie
pomiary (5/20/25/30/75%) wypadły w granicach <1W od tej interpolacji, więc 3 punkty
kalibracyjne na kanał wystarczają - nie ma potrzeby gęstszej siatki punktów w modelu.

**Uwaga:** rzeczywiste 76,6W/kanał przy 100% to prawie 2× więcej niż wcześniejsze wyliczenie
elektryczne "na papierze" (~42W/kanał, 1,4A × 30V, patrz sekcja Elektryka wyżej) - realny Vf/
prąd LED i straty na driverach okazały się wyraźnie wyższe niż założenie z etapu projektowania.
Dobrze to mieć w pamięci przy doborze zasilacza do kolejnych podobnych projektów.

Wartości `p10`/`p50`/`p100`/`idlePowerW` w `config_manager.h` (domyślne dla świeżego/
zresetowanego urządzenia) i na żywym urządzeniu (przez `/api/debug/set_power_calibration?
idle=&p10=&p50=&p100=`, bez potrzeby factory resetu) zaktualizowane zgodnie z powyższym.

## Kanały inwersji PWM

`kChannelInverted` w `main.cpp` domyślnie `false` dla wszystkich 5 kanałów - polaryzacja
zależy od konkretnego drivera buck CC, którego jeszcze nie zbudowano. Zweryfikować na gotowym
sprzęcie (jeśli przy 0% PWM dioda świeci na pełnej mocy, ten kanał ma odwróconą logikę -
przestawić na `true`, dokładnie jak w oryginalnym reefLamp).
