# PCB BCQ-12761 — wymiary

Gotowa płytka MCPCB kupiona pod diody 3W (10s2p), nadruk producenta: `105X92MM 10C2B 20W`,
`BCQ-12761`. "10C2B" = 10 w szeregu × 2 równolegle — dokładnie topologia z
[lighting-spectrum-recommendations.md](lighting-spectrum-recommendations.md).

Grubość płyty: **1mm** (zmierzone fizycznie przez użytkownika).

Wymiary zmierzone analizą zdjęcia (kalibracja względem nadrukowanych na płytce 105×92mm),
dokładność ok. ±0,2-0,3mm. **Średnicę otworów montażowych zweryfikuj suwmiarką** przed
zamówieniem śrub — to jedyny wymiar, gdzie różnica ma praktyczne znaczenie (dobór M2.5/M3).

Model 3D (płyta + 6 otworów + markery pól lutowniczych) do importu w Fusion 360:
[BCQ-12761.step](BCQ-12761.step).

![Płytka BCQ-12761](img/BCQ-12761-board.png)

## Uwaga: moc znamionowa płytki

Nadruk mówi "20W" — my celujemy w ~42W/płytkę (3W LED × 20, patrz dokument spektrum). Prądowo
to bez znaczenia (1,4A to mało dla miedzi na MCPCB), ale warto zapytać sprzedawcę czy laminat/
grubość miedzi tej konkretnej płytki udźwignie 2× więcej ciepła niż jej nominalna specyfikacja.

## Siatka diod — 4 rzędy × 5 kolumn (20 pozycji)

- Rozstaw kolumn: **22,0mm**, środki przy X = 8,6 / 30,6 / 52,6 / 74,6 / 96,6mm (od lewej krawędzi)
- Rozstaw rzędów: **24,6mm**, środki przy Y = 8,0 / 32,6 / 57,1 / 81,8mm (od górnej krawędzi)

## Pady diody (widok szczegółowy)

Każda pozycja LED ma trzy oddzielne pola: jeden okrągły pad termiczny (bez prądu) i dwa
prostokątne pady zasilające (+ i -), przesunięte po przekątnej względem środka.

![Detal pada diody](img/BCQ-12761-pad-detail.png)

| Element | Wymiar | Funkcja | Pozycja względem środka LED |
|---|---|---|---|
| Pad termiczny (okrągły, ciemny krążek) | **⌀ ~6,1mm** | odprowadzanie ciepła, **bez prądu** | wyśrodkowany |
| Pierścień w druku wokół pada termicznego | ⌀ ~8,3mm | tylko wizualne wyrównanie chipu (pasuje do ø8.0mm obudowy z datasheetu LCFOCUS) | wyśrodkowany |
| Pad "-" (prostokąt) | **~3,1 × 2,1mm** | zasilanie, katoda | -6,8mm w X, +1,3mm w Y (lewo, lekko w dół) |
| Pad "+" (prostokąt) | **~3,1 × 2,0mm** | zasilanie, anoda | +6,8mm w X, -1,2mm w Y (prawo, lekko w górę) |

Pad termiczny lutować siatką otworów w sicie (nie jednym pełnym otworem) — patrz uzasadnienie
w rozmowie o pastcie lutowniczej. Pady +/- lutować normalnie, pełnym pokryciem pasty.

## Otwory montażowe

5 otworów, **⌀ ~3,6mm** (najbliżej M3 z lekkim luzem — zweryfikuj suwmiarką), układ: 1 na
środku płytki + 4 symetryczne w rogach.

| Otwór | X (mm od lewej) | Y (mm od góry) |
|---|---|---|
| 1 (góra-lewo) | 16,5 | 17,1 |
| 2 (góra-prawo) | 88,4 | 17,1 |
| 3 (środek) | 52,4 | 45,0 |
| 4 (dół-lewo) | 16,4 | 73,1 |
| 5 (dół-prawo) | 88,4 | 73,0 |

Układ współrzędnych: origin (0,0) w lewym górnym rogu płytki, X rośnie w prawo, Y rośnie w dół.

## Otwór na przewód zasilający (6.)

Dodatkowy, osobny otwór — po prawej stronie płytki, blisko krawędzi, mniej więcej w połowie
wysokości. Styka się z pierścieniem skrajnej prawej diody 3. rzędu. **Potwierdzone fizycznie
przez pomiar na płytce:** to pełny okrągły otwór (nie wcięcie do krawędzi), krawędź otworu
odsunięta od krawędzi płytki o ok. 2mm.

![Detal otworu na przewód](img/BCQ-12761-wire-hole-detail.png)

| Otwór | X (mm od lewej) | Y (mm od góry) | ⌀ | Margines od prawej krawędzi |
|---|---|---|---|---|
| 6 (przewód zasilający) | ~101,3 | ~54,3 | ~3,4mm | ~2mm (zmierzone fizycznie) |
