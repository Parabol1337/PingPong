#include <Adafruit_NeoPixel.h>
#ifdef __AVR__
#include <avr/power.h>
#endif 

// ==============================
// Konstante Definitionen
// ==============================

#define STRIP_PIN     10
#define STRIP_START   0
#define STRIP_END     69
#define NUM_PIXELS    (STRIP_END - STRIP_START + 1)

#define PLAYER1_INPUT 11 // Taster Spieler 1 (Blau)
#define PLAYER2_INPUT 8  // Taster Spieler 2 (Rot)
#define PLAYER1_LED   12 // LED Spieler 1
#define PLAYER2_LED   9  // LED Spieler 2

#define START_INPUT   7  // Start-Taster
#define START_LED     6  // Start-LED
#define RESET_INPUT   5  // Reset-Taster
#define RESET_LED     4  // Reset-LED

#define FLASH_SPEED   2    // ms für Punkte-LED-Flackern
#define STEP_SPEED    1.5  // ms pro Schritt – Ballgeschwindigkeit
#define START_SPEED   50   // Startgeschwindigkeit des Balls (ms)
#define GAMEMAX       5    // Gewinnpunktzahl
#define BASE          10   // Größe der Homebase (Reaktionsbereich)

// ==============================
// LED-Streifen Setup
// ==============================

Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_PIXELS, STRIP_PIN, NEO_GRB + NEO_KHZ800);

// ==============================
// Globale Variablen
// ==============================

unsigned long lastFlash;
byte cntFlash;
bool upFlash;

int homeBase = BASE;
int pingcnt = 0;

unsigned long lastBall;
byte speedBall = START_SPEED;
bool dirBall = false; // false = links, true = rechts
int posiBall;
int waitStart;

int gameState = 0;  // 0=warteStart, 1=laufend, 2=Pause, 3=Spielende
int p1Count = 0;
int p2Count = 0;

// ==============================
// Setup
// ==============================

void setup() {
  // Eingänge mit Pull-Ups
  pinMode(START_INPUT, INPUT_PULLUP);
  pinMode(RESET_INPUT, INPUT_PULLUP);
  pinMode(PLAYER1_INPUT, INPUT_PULLUP);
  pinMode(PLAYER2_INPUT, INPUT_PULLUP);

  // LED-Ausgänge
  pinMode(START_LED, OUTPUT);
  pinMode(RESET_LED, OUTPUT);
  pinMode(PLAYER1_LED, OUTPUT);
  pinMode(PLAYER2_LED, OUTPUT);

  // LED-Streifen initialisieren
  strip.begin();
  strip.setBrightness(255);
  strip.show();
}

// ==============================
// Hauptloop
// ==============================

void loop() {
  // LED-Flackereffekt für Punkteanzeige
  if (millis() - lastFlash >= FLASH_SPEED) {
    lastFlash = millis();
    upFlash ? cntFlash++ : cntFlash--;
    if (cntFlash == 255) upFlash = false;
    if (cntFlash == 0) upFlash = true;
  }

  // Spielablauf-Timer
  if (millis() - lastBall >= speedBall) {
    lastBall = millis();

    switch (gameState) {

      case 0: // Spiel wartet auf Start
        pingcnt = 0;
        homeBase = BASE;
        posiBall = NUM_PIXELS / 2;
        dirBall = !dirBall; // Richtung zufällig wechseln
        speedBall = START_SPEED;
        setPlayground();
        digitalWrite(START_LED, HIGH);

        if (!digitalRead(START_INPUT)) {
          gameState = 1;
          digitalWrite(START_LED, LOW);
        }
        break;

      case 1: // Spiel läuft
        waitStart = 0;

        if (dirBall) {
          // Ball bewegt sich nach rechts -> Spieler 2
          digitalWrite(PLAYER2_LED, HIGH);
          digitalWrite(PLAYER1_LED, LOW);
          posiBall++;

          if (!digitalRead(PLAYER2_INPUT)) {
            if (posiBall >= STRIP_END - homeBase) {
              dirBall = !dirBall;
              speedBall = (STRIP_END - posiBall + 4) * STEP_SPEED;
              pingcnt++;
            } else {
              p1Count++;
              dirBall = true;
              gameState = 2;
            }
          }

          if (posiBall > STRIP_END + 1) {
            p1Count++;
            dirBall = true;
            gameState = 2;
          }

        } else {
          // Ball bewegt sich nach links -> Spieler 1
          digitalWrite(PLAYER1_LED, HIGH);
          digitalWrite(PLAYER2_LED, LOW);
          posiBall--;

          if (!digitalRead(PLAYER1_INPUT)) {
            if (posiBall <= STRIP_START + homeBase) {
              dirBall = !dirBall;
              speedBall = (posiBall - STRIP_START + 4) * STEP_SPEED;
              pingcnt++;
            } else {
              p2Count++;
              dirBall = false;
              gameState = 2;
            }
          }

          if (posiBall < STRIP_START - 1) {
            p2Count++;
            dirBall = false;
            gameState = 2;
          }
        }

        // Nach 10 Pings verkleinere Homebase
        if (pingcnt > 10) {
          pingcnt = 0;
          if (homeBase > 4) homeBase--;
        }

        setPlayground();
        break;

      case 2: // Pause nach Punkt
        digitalWrite(RESET_LED, HIGH);

        if (!digitalRead(RESET_INPUT)) {
          gameState = 0;
          p1Count = 0;
          p2Count = 0;
          digitalWrite(RESET_LED, LOW);
        }

        if (p1Count >= GAMEMAX || p2Count >= GAMEMAX) {
          gameState = 3;
        }
      
        posiBall=STRIP_END+1;

        digitalWrite(PLAYER1_LED, LOW);
        digitalWrite(PLAYER2_LED, LOW);

        // Start durch Spieler
        if (waitStart++ >= 50) {


          // Bereite nächsten Ball vor
          posiBall = NUM_PIXELS / 2;
          speedBall = START_SPEED;

          digitalWrite(PLAYER1_LED, dirBall);
          digitalWrite(PLAYER2_LED, !dirBall);
          
          
          if (dirBall && !digitalRead(PLAYER1_INPUT) && digitalRead(PLAYER2_INPUT)) {
            gameState = 1;
          }
          if (!dirBall && !digitalRead(PLAYER2_INPUT) && digitalRead(PLAYER1_INPUT)) {
            gameState = 1;
          }

          
          
        }

        setPlayground();
        setCount();
        break;

      case 3: // Spielende
        digitalWrite(RESET_LED, HIGH);
        digitalWrite(PLAYER1_LED, LOW);
        digitalWrite(PLAYER2_LED, LOW);
        if (!digitalRead(RESET_INPUT)) {
          gameState = 0;
          p1Count = 0;
          p2Count = 0;
          digitalWrite(RESET_LED, LOW);
        }
        setWinner();
        break;
    }

    strip.show();
  }
}

// ==============================
// Hilfsfunktionen
// ==============================

// Ballposition + HomeBase anzeigen
void setPlayground() {
  for (uint16_t i = STRIP_START; i <= STRIP_END; i++) {
    if (i == posiBall && posiBall <= STRIP_END) {
      strip.setPixelColor(i, dirBall ? strip.Color(0, 0, 255) : strip.Color(255, 0, 0));
    } else if (i <= STRIP_START + homeBase || i >= STRIP_END - homeBase) {
      strip.setPixelColor(i, strip.Color(20, 20, 0)); // Homebase-Bereich
    } else {
      strip.setPixelColor(i, strip.Color(0, 0, 0)); // leer
    }
  }
}

// Punkte-Anzeige
void setCount() {
  for (uint16_t i = STRIP_START; i < p1Count * NUM_PIXELS / 2 / GAMEMAX; i++) {
    strip.setPixelColor(i, strip.Color(0, 0, cntFlash)); // Spieler 1 (Blau)
  }
  for (uint16_t i = STRIP_END; i > STRIP_END - (p2Count * NUM_PIXELS / 2 / GAMEMAX); i--) {
    strip.setPixelColor(i, strip.Color(cntFlash, 0, 0)); // Spieler 2 (Rot)
  }
}

// Gewinn-Anzeige
void setWinner() {
  for (uint16_t i = STRIP_START; i <= STRIP_END; i++) {
    if (p2Count >= GAMEMAX) strip.setPixelColor(i, strip.Color(cntFlash, 0, 0));
    if (p1Count >= GAMEMAX) strip.setPixelColor(i, strip.Color(0, 0, cntFlash));
  }
}
