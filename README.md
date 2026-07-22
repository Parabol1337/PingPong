# Arduino PingPong

Ein Zwei-Spieler-Reaktionsspiel für Arduino mit einem adressierbaren NeoPixel-LED-Streifen. Ein Lichtpunkt bewegt sich zwischen beiden Spielern hin und her und muss jeweils im eigenen Reaktionsbereich zurückgespielt werden.

## Spielprinzip

- Der Ball startet in der Mitte des LED-Streifens.
- Spieler 1 spielt auf der linken Seite, Spieler 2 auf der rechten Seite.
- Der jeweilige Taster darf nur gedrückt werden, wenn sich der Ball in der eigenen Homebase befindet.
- Ein zu früher Tastendruck oder ein verpasster Ball gibt dem Gegner einen Punkt.
- Nach längeren Ballwechseln wird die Homebase kleiner und das Spiel schwieriger.
- Wer zuerst 5 Punkte erreicht, gewinnt.

## Hardware

- Arduino-kompatibles Board
- WS2812B-/NeoPixel-LED-Streifen mit 70 LEDs
- 4 Taster: Spieler 1, Spieler 2, Start und Reset
- 4 Status-LEDs mit passenden Vorwiderständen
- Externe 5-V-Stromversorgung für den LED-Streifen empfohlen
- Gemeinsame Masse zwischen Arduino und LED-Streifen

## Pinbelegung

| Funktion | Arduino-Pin |
|---|---:|
| NeoPixel-Datenleitung | 10 |
| Taster Spieler 1 | 11 |
| LED Spieler 1 | 12 |
| Taster Spieler 2 | 8 |
| LED Spieler 2 | 9 |
| Start-Taster | 7 |
| Start-LED | 6 |
| Reset-Taster | 5 |
| Reset-LED | 4 |

Die Taster verwenden `INPUT_PULLUP` und müssen deshalb beim Drücken den jeweiligen Eingang mit GND verbinden.

## Abhängigkeiten

Benötigt wird die Arduino-Bibliothek:

- `Adafruit NeoPixel`

Sie kann in der Arduino IDE über **Werkzeuge → Bibliotheken verwalten** installiert werden.

## Installation

1. Repository herunterladen oder klonen.
2. `PingPong.ino` in der Arduino IDE öffnen.
3. Die Bibliothek `Adafruit NeoPixel` installieren.
4. Das verwendete Board und den seriellen Port auswählen.
5. Den Sketch kompilieren und auf den Arduino laden.

## Bedienung

1. Start-Taster drücken, um ein Spiel zu beginnen.
2. Den eigenen Spielertaster drücken, sobald der Ball die eigene Homebase erreicht.
3. Nach einem Punkt startet der berechtigte Spieler den nächsten Ball mit seinem Taster.
4. Mit dem Reset-Taster kann der Spielstand zurückgesetzt werden.

## Konfiguration

Wichtige Werte können am Anfang von `PingPong.ino` angepasst werden:

| Konstante | Bedeutung | Standard |
|---|---|---:|
| `NUM_PIXELS` | Anzahl verwendeter LEDs | 70 |
| `START_SPEED` | Startgeschwindigkeit des Balls | 50 ms |
| `STEP_SPEED` | Geschwindigkeitsfaktor | 1,5 ms |
| `GAMEMAX` | Punkte zum Gewinnen | 5 |
| `BASE` | Größe der Homebase | 10 LEDs |

## Hinweis zur Stromversorgung

Ein LED-Streifen mit 70 LEDs kann bei hoher Helligkeit deutlich mehr Strom benötigen, als ein Arduino über seinen 5-V-Pin sicher liefern kann. Verwende eine ausreichend dimensionierte externe 5-V-Stromversorgung und verbinde deren Masse mit der Arduino-Masse.
