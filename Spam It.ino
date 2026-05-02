#include <Adafruit_NeoPixel.h>

// ===================== CONFIG =====================
#define MAXLED 120
#define PIN_LED A0
#define PIN_P1 7
#define PIN_P2 6
#define PIN_AUDIO 3
#define BULB_PIN 4

Adafruit_NeoPixel track = Adafruit_NeoPixel(MAXLED, PIN_LED, NEO_GRB + NEO_KHZ800);

// ===================== GAME VARIABLES =====================
int NPIXELS = MAXLED;

float speed1 = 0, speed2 = 0;
float dist1 = 0, dist2 = 0;

byte loop1 = 0, loop2 = 0;
byte loop_max = 8;

float ACEL = 0.25;
float kf = 0.015;

byte flag_sw1 = 0, flag_sw2 = 0;

// ===================== RED LIGHT SYSTEM =====================
bool redLight = false;
unsigned long lastLightChange = 0;
unsigned long lightDuration = 5000;

// ===================== PENALTY =====================
bool penalty1 = false, penalty2 = false;
unsigned long penaltyStart1 = 0, penaltyStart2 = 0;
unsigned long penaltyTime = 2000;

// ===================== BLINK SYSTEM =====================
bool blinkState = false;
unsigned long lastBlink = 0;
unsigned long blinkInterval = 200;

// ===================== NORMAL INCLINES =====================
int incline1Start = 30;
int incline1End   = 35;

int incline2Start = 80;
int incline2End   = 85;

float inclineForce = 0.05;

// ===================== BANKED TURN (REALISTIC) =====================
int turnStart = 14;
int turnEnd   = 21;

float idealSpeed = 1.5;     // safe speed for turn
float turnStrength = 0.12;  // braking intensity

// ===================== SETUP =====================
void setup() {
  track.begin();
  track.setBrightness(50);

  pinMode(PIN_P1, INPUT_PULLUP);
  pinMode(PIN_P2, INPUT_PULLUP);
  pinMode(PIN_AUDIO, OUTPUT);
  pinMode(BULB_PIN, OUTPUT);

  digitalWrite(BULB_PIN, LOW);
  Serial.begin(9600);
}

// ===================== LOOP =====================
void loop() {

  unsigned long now = millis();

  // ---------- BLINK ----------
  if (now - lastBlink > blinkInterval) {
    blinkState = !blinkState;
    lastBlink = now;
  }

  // ---------- RED/GREEN ----------
  if (now - lastLightChange > lightDuration) {

    redLight = !redLight;
    lastLightChange = now;

    if (redLight) {
      lightDuration = random(2000, 4000);
      digitalWrite(BULB_PIN, HIGH);
      tone(PIN_AUDIO, 3000, 400);
    } else {
      lightDuration = random(4000, 7000);
      digitalWrite(BULB_PIN, LOW);
      tone(PIN_AUDIO, 3000, 300);
    }
  }

  // ---------- CLEAR TRACK ----------
  for (int i = 0; i < NPIXELS; i++) {
    track.setPixelColor(i, track.Color(0, 0, 0));
  }

  // ---------- DRAW BANKED TURN (BLUE) ----------
  for (int i = turnStart; i <= turnEnd; i++) {
    track.setPixelColor(i, track.Color(0, 0, 255));
  }

  // ---------- DRAW INCLINES (RED) ----------
  for (int i = incline1Start; i <= incline1End; i++) {
    track.setPixelColor(i, track.Color(255, 0, 0));
  }
  for (int i = incline2Start; i <= incline2End; i++) {
    track.setPixelColor(i, track.Color(255, 0, 0));
  }

  // ---------- PLAYER INPUT ----------
  if ((flag_sw1 == 1) && (digitalRead(PIN_P1) == LOW)) {
    flag_sw1 = 0;
    if (!redLight && !penalty1) speed1 += ACEL;
    else {
      penalty1 = true;
      penaltyStart1 = now;
      speed1 = 0;
      tone(PIN_AUDIO, 3000, 600);
    }
  }
  if ((flag_sw1 == 0) && (digitalRead(PIN_P1) == HIGH)) flag_sw1 = 1;

  if ((flag_sw2 == 1) && (digitalRead(PIN_P2) == LOW)) {
    flag_sw2 = 0;
    if (!redLight && !penalty2) speed2 += ACEL;
    else {
      penalty2 = true;
      penaltyStart2 = now;
      speed2 = 0;
      tone(PIN_AUDIO, 3000, 600);
    }
  }
  if ((flag_sw2 == 0) && (digitalRead(PIN_P2) == HIGH)) flag_sw2 = 1;

  // ---------- FRICTION ----------
  speed1 -= speed1 * kf;
  speed2 -= speed2 * kf;

  // ---------- POSITION ----------
  int pos1 = (int)dist1 % NPIXELS;
  int pos2 = (int)dist2 % NPIXELS;

  // ---------- INCLINE EFFECT ----------
  if ((pos1 >= incline1Start && pos1 <= incline1End) ||
      (pos1 >= incline2Start && pos1 <= incline2End)) {
    speed1 -= inclineForce;
  }

  if ((pos2 >= incline1Start && pos2 <= incline1End) ||
      (pos2 >= incline2Start && pos2 <= incline2End)) {
    speed2 -= inclineForce;
  }

  // ---------- REAL BANKED TURN (NO BOOST) ----------
  if (pos1 >= turnStart && pos1 <= turnEnd) {
    if (speed1 > idealSpeed) {
      float excess = speed1 - idealSpeed;
      speed1 -= excess * turnStrength;
    }
  }

  if (pos2 >= turnStart && pos2 <= turnEnd) {
    if (speed2 > idealSpeed) {
      float excess = speed2 - idealSpeed;
      speed2 -= excess * turnStrength;
    }
  }

  // ---------- PENALTY ----------
  if (penalty1) {
    speed1 = 0;
    if (now - penaltyStart1 > penaltyTime) penalty1 = false;
  }

  if (penalty2) {
    speed2 = 0;
    if (now - penaltyStart2 > penaltyTime) penalty2 = false;
  }

  // ---------- UPDATE POSITION ----------
  dist1 += speed1;
  dist2 += speed2;

  pos1 = (int)dist1 % NPIXELS;
  pos2 = (int)dist2 % NPIXELS;

  // ---------- DRAW CARS ----------
  for (int i = 0; i < 3; i++) {

    // Player 1
    if (penalty1) {
      if (blinkState)
        track.setPixelColor((pos1 + i) % NPIXELS, track.Color(255, 0, 255));
    } else {
      track.setPixelColor((pos1 + i) % NPIXELS, track.Color(255, 0, 255));
    }

    // Player 2
    if (penalty2) {
      if (blinkState)
        track.setPixelColor((pos2 + i) % NPIXELS, track.Color(0, 255, 255));
    } else {
      track.setPixelColor((pos2 + i) % NPIXELS, track.Color(0, 255, 255));
    }
  }

  // ---------- LAP ----------
  if (dist1 > NPIXELS * loop1) {
    loop1++;
    tone(PIN_AUDIO, 3000, 200);
  }

  if (dist2 > NPIXELS * loop2) {
    loop2++;
    tone(PIN_AUDIO, 3000, 200);
  }

  // ---------- WIN ----------
  if (loop1 >= loop_max) {
    for (int i = 0; i < NPIXELS; i++)
      track.setPixelColor(i, track.Color(255, 0, 255));
    track.show();
    tone(PIN_AUDIO, 3000, 800);
    delay(3000);
    resetGame();
  }

  if (loop2 >= loop_max) {
    for (int i = 0; i < NPIXELS; i++)
      track.setPixelColor(i, track.Color(0, 255, 255));
    track.show();
    tone(PIN_AUDIO, 2500, 800);
    delay(3000);
    resetGame();
  }

  track.show();
  delay(10);
}

// ===================== RESET =====================
void resetGame() {
  speed1 = 0;
  speed2 = 0;
  dist1 = 0;
  dist2 = 0;
  loop1 = 0;
  loop2 = 0;
  penalty1 = false;
  penalty2 = false;
}