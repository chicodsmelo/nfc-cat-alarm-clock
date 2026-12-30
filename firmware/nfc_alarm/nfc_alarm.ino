// NFC cat alarm clock, XIAO ESP32-C3. UNTESTED: never compiled or run on hardware.
// Flow: alarm rings -> phone taps the PN532 (which emulates an NFC tag holding a URL)
// -> phone solves a sum on a page served by this board -> wake up or snooze 5 min.

#include <WiFi.h>
#include <WebServer.h>
#include <Preferences.h>
#include <Wire.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>
#include <PN532_I2C.h>
#include <emulatetag.h>
#include <time.h>
#include "secrets.h"

// Pins, from hardware/kicad
const int PIN_HOUR = D3;    // SW1
const int PIN_MINUTE = D2;  // SW2
const int PIN_TOGGLE = D1;  // SW3 (SW4 on D0 is unused; D0 is a boot strapping pin)
const int PIN_BUZZER = D7;
const int TFT_CS_PIN = D8, TFT_DC_PIN = D6, TFT_SCK_PIN = D9, TFT_MOSI_PIN = D10;

const char *TIMEZONE = "<-01>1<+00>,M3.5.0/0,M10.5.0/1";  // Azores
const unsigned long SNOOZE_MS = 5UL * 60 * 1000;

Adafruit_ST7789 tft(TFT_CS_PIN, TFT_DC_PIN, -1);  // reset is tied to 3V3
PN532_I2C pn532i2c(Wire);                          // SDA = D4, SCL = D5
EmulateTag tag(pn532i2c);
WebServer server(80);
Preferences prefs;

enum State { IDLE, RINGING, SOLVED, SNOOZING };
State state = IDLE;

int alarmHour = 7, alarmMinute = 0;
bool alarmOn = false, nfcOk = false;
long lastFired = -1;
unsigned long snoozeStart = 0;
char token[9] = "";
char url[64] = "";
int a, b, c;

void newQuestion() {
  a = random(6, 20);
  b = random(6, 20);
  c = random(10, 100);
}

void startRinging() {
  state = RINGING;
  snprintf(token, sizeof(token), "%08lx", (unsigned long)esp_random());
  snprintf(url, sizeof(url), "http://%s/?t=%s", WiFi.localIP().toString().c_str(), token);
  newQuestion();

  // NDEF URI record with no prefix abbreviation
  uint8_t ndef[80];
  size_t len = strlen(url);
  ndef[0] = 0xD1; ndef[1] = 0x01; ndef[2] = len + 1; ndef[3] = 'U'; ndef[4] = 0x00;
  memcpy(ndef + 5, url, len);
  tag.setNdefFile(ndef, len + 5);
}

bool authorized() {
  return (state == RINGING || state == SOLVED) && server.arg("t") == token;
}

void sendPage(const String &body) {
  server.send(200, "text/html",
              "<!doctype html><meta charset=utf-8><meta name=viewport content='width=device-width'>"
              "<title>Wake up</title><body style='font:1.5rem sans-serif;text-align:center'>" + body);
}

String hiddenToken() {
  return String("<input type=hidden name=t value=") + token + ">";
}

void showQuestion() {
  sendPage("<form method=post action=/answer>" + hiddenToken() +
           "<p><label for=a>" + String(a) + " &times; " + b + " + " + c + " = ?</label></p>"
           "<input id=a name=a inputmode=numeric autofocus><button>Check</button></form>");
}

void showChoice() {
  sendPage("<p>Correct.</p><form method=post action=/finish>" + hiddenToken() +
           "<button name=do value=wake>I'm awake</button> "
           "<button name=do value=snooze>5 more minutes</button></form>");
}

void handleRoot() {
  if (!authorized()) return server.send(403, "text/plain", "Tap the clock while it is ringing.");
  if (state == SOLVED) showChoice();
  else showQuestion();
}

void handleAnswer() {
  if (!authorized()) return server.send(403, "text/plain", "Expired. Tap the clock again.");
  if (server.arg("a").toInt() == (long)a * b + c) {
    state = SOLVED;  // buzzer stops here
    snoozeStart = millis();
    showChoice();
  } else {
    newQuestion();
    showQuestion();
  }
}

void handleFinish() {
  if (!authorized() || state != SOLVED) return server.send(403, "text/plain", "Solve the sum first.");
  if (server.arg("do") == "snooze") {
    state = SNOOZING;
    snoozeStart = millis();
    sendPage("<p>5 more minutes.</p>");
  } else {
    state = IDLE;
    sendPage("<p>Good morning.</p>");
  }
  token[0] = '\0';
}

bool pressed(int pin) {
  static unsigned long last[22];
  static bool was[22];
  bool down = digitalRead(pin) == LOW;
  bool hit = down && !was[pin] && millis() - last[pin] > 30;
  if (down != was[pin]) last[pin] = millis();
  was[pin] = down;
  return hit;
}

void draw() {
  static String shown;
  struct tm t;
  char clock[6] = "--:--";
  if (getLocalTime(&t, 0)) strftime(clock, sizeof(clock), "%H:%M", &t);

  char info[64];
  if (state == RINGING) snprintf(info, sizeof(info), "%s", nfcOk ? "TAP YOUR PHONE" : url);
  else if (state == SOLVED) snprintf(info, sizeof(info), "Choose on phone");
  else if (state == SNOOZING) snprintf(info, sizeof(info), "Snoozing");
  else snprintf(info, sizeof(info), "Alarm %02d:%02d %s%s", alarmHour, alarmMinute,
                alarmOn ? "ON" : "OFF", nfcOk ? "" : " NFC?");

  String now = String(clock) + info;
  if (now == shown) return;
  shown = now;
  tft.fillScreen(ST77XX_BLACK);
  tft.setTextColor(ST77XX_WHITE);
  tft.setTextSize(9);
  tft.setCursor(25, 30);
  tft.print(clock);
  tft.setTextSize(state == RINGING && !nfcOk ? 1 : 2);
  tft.setCursor(8, 130);
  tft.print(info);
}

void setup() {
  Serial.begin(115200);
  pinMode(PIN_HOUR, INPUT_PULLUP);
  pinMode(PIN_MINUTE, INPUT_PULLUP);
  pinMode(PIN_TOGGLE, INPUT_PULLUP);
  pinMode(PIN_BUZZER, OUTPUT);

  SPI.begin(TFT_SCK_PIN, -1, TFT_MOSI_PIN, TFT_CS_PIN);
  tft.init(170, 320);
  tft.setRotation(1);

  prefs.begin("alarm");
  alarmHour = prefs.getInt("h", 7);
  alarmMinute = prefs.getInt("m", 0);
  alarmOn = prefs.getBool("on", false);

  nfcOk = tag.init();

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);  // reconnects on its own
  configTzTime(TIMEZONE, "pool.ntp.org");

  server.on("/", HTTP_GET, handleRoot);
  server.on("/answer", HTTP_POST, handleAnswer);
  server.on("/finish", HTTP_POST, handleFinish);
  server.begin();
}

void loop() {
  server.handleClient();

  // Buttons only edit the alarm while idle, so they can't silence it
  bool h = pressed(PIN_HOUR), m = pressed(PIN_MINUTE), on = pressed(PIN_TOGGLE);
  if (state == IDLE && (h || m || on)) {
    if (h) alarmHour = (alarmHour + 1) % 24;
    if (m) alarmMinute = (alarmMinute + 1) % 60;
    if (on) alarmOn = !alarmOn;
    prefs.putInt("h", alarmHour);
    prefs.putInt("m", alarmMinute);
    prefs.putBool("on", alarmOn);
  }

  struct tm t;
  if (state == IDLE && alarmOn && getLocalTime(&t, 0) && t.tm_hour == alarmHour && t.tm_min == alarmMinute) {
    long stamp = t.tm_yday * 1440L + t.tm_hour * 60 + t.tm_min;
    if (stamp != lastFired) {
      lastFired = stamp;
      startRinging();
    }
  }
  // SOLVED too: if nobody picks wake or snooze (fell asleep, closed the page), ring again
  if ((state == SNOOZING || state == SOLVED) && millis() - snoozeStart >= SNOOZE_MS) startRinging();

  draw();

  if (state == RINGING) {
    if (millis() % 600 < 300) tone(PIN_BUZZER, 2700);
    else noTone(PIN_BUZZER);
    // shortcut: emulate() blocks the loop (beep and web wait with it); move to a FreeRTOS task if it stutters
    if (nfcOk) tag.emulate(150);
  } else {
    noTone(PIN_BUZZER);
  }
}
