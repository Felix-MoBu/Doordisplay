#include <WiFi.h>
#include <Wire.h>
#include "display.h"
#include "touch.h"
#include "customPaint.h"
#include "storage.h"
#include "network.h"
#include "time.h"


const char* ntpServer = "pool.ntp.org";
const long gmtOffset_sec = 3600;      // Ihr Zeitzonen-Offset in Sekunden (z.B. +1 Stunde für CET)
const int daylightOffset_sec = 3600;  // Sommerzeit-Offset in Sekunden (1 Stunde)

struct tm timeInfo;
struct tm timeInfoTomorrow;


void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println("Start Display init");

  pinMode(2, OUTPUT);
  digitalWrite(2, HIGH);
  tft.init();

  Wire.begin(6, 7);  // SDA, SCL
  Touch_Init();

  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("Starting...", 50, 120, 4);

  Serial.println("Display OK");

  eeprom_initialize();
  setupWiFi();

  Serial.println("WiFi starting...");

  configTime(gmtOffset_sec, daylightOffset_sec, ntpServer);

  tft.fillScreen(TFT_RED);
  delay(1000);
  tft.fillScreen(TFT_GREEN);
  delay(1000);
  tft.fillScreen(TFT_BLUE);
  delay(1000);

  if(getLocalTime(&timeInfo)){
      strftime(bootTime, sizeof(bootTime), "%d.%m.%Y %H:%M:%S", &timeInfo);
  }
}

void disableScreen() {
  tft.fillScreen(TFT_BLACK);
  digitalWrite(2, LOW);
}

void enableScreen() {
  digitalWrite(2, HIGH);
}

bool paintNextEvent() {
  int paintColor = TFT_RED;
  // if (nextEvent.indexOf("Rest") >= 0) {
  //   paintColor = TFT_BLACK;
  // } else if (nextEvent.indexOf("Gelb") >= 0) {
  //   paintColor = TFT_YELLOW;
  // } else if (nextEvent.indexOf("Papier") >= 0) {
  //   paintColor = TFT_BLUE;
  // }
  paintBin("Restmuell", paintColor);
}

int frameIndex = 0;
int ackFrame = 0;
bool showTick = true;
bool showNextEvent = false;
int lastEvent = 0;
bool newTick = true;
int touchLastX = 0;
int touchDiffX = 0;
int touchLastY = 0;
int touchDiffY = 0;

void loop() {
  delay(50);

  server_listen();

  // check once every minute
  if (frameIndex == 0) {
    if(!getLocalTime(&timeInfo)){
      paintError("Zeitserver nicht", "erreichbar");
      Serial.println("Fehler beim Abrufen der Uhrzeit");
      delay(1000);
      return;
    }

    if (!getEvent()) {
      paintError("Data Server", "nicht erreichbar!");
      delay(1000);
    }

    time_t tomorrow = time(nullptr) + 86400;
    localtime_r(&tomorrow, &timeInfoTomorrow);
    int longDateTomorrow = ((timeInfoTomorrow.tm_year + 1900) * 10000) + ((timeInfoTomorrow.tm_mon + 1) * 100) + timeInfoTomorrow.tm_mday;
    int longDate = ((timeInfo.tm_year + 1900) * 10000) + ((timeInfo.tm_mon + 1) * 100) + timeInfo.tm_mday;

    if (timeInfo.tm_hour >= 15 && longDateTomorrow == nextEventStart) {
      showNextEvent = true;
    } else if (timeInfo.tm_hour < 10 && longDate == nextEventStart) {
      showNextEvent = true;
    } else {
      showNextEvent = false;
    }

    if (showNextEvent) {
      int paintColor = TFT_RED;
      int newEvent = -1;
      if (nextEvent.indexOf("Rest") >= 0) {
        paintColor = TFT_BLACK;
        newEvent = 1;
      } else if (nextEvent.indexOf("Gelb") >= 0) {
        paintColor = TFT_YELLOW;
        newEvent = 2;
      } else if (nextEvent.indexOf("Papier") >= 0) {
        paintColor = TFT_BLUE;
        newEvent = 3;
      }
      if (lastEvent != newEvent) {
        showTick = false;
        paintBin(nextEvent, paintColor);
        delay(5);
      }
    }
  }

  if (Touch_IsPressed()) {
    enableScreen();
    if (touchLastX > 0) {   // swipe <->
      int newTouchDiffX = touchLastX - Touch_GetLocation_X();
      if (touchDiffX > 0) {
        if (newTouchDiffX - touchDiffX > -10) {
          paintText("left");
          delay(1000);
          newTick = true;
        }
      }
      touchDiffX = newTouchDiffX;
    }
    if (Ring_DrawNextFrame()) {   // ack ring
      ackFrame++;
      if (ackFrame == 2) {
        showTick = true;
        ackFrame = 0;
      }
    }
    touchLastX = Touch_GetLocation_X();
    touchLastY = Touch_GetLocation_Y();
  } else {
    int touchLastX = 0;
    int touchLastY = 0;
    Ring_Reset();
  }

  if (showTick) {
    if (frameIndex % 19 == 0) {
      if (!getLocalTime(&timeInfo)) {
        Serial.println("Aktuelle Zeit konnte nicht geladen werden");
      }
      char timeStringBuff[18];
      strftime(timeStringBuff, sizeof(timeStringBuff), "%H:%M:%S", &timeInfo);
      paintTick(String(timeStringBuff), newTick);  //getTime(now));
      newTick = false;
    }
  } else {
    newTick = true;
  }

  // if (Touch_IsPressed()) {
  //   Serial.printf("X: %d\n", Touch_GetLocation_X());
  //   Serial.printf("Y: %d\n", Touch_GetLocation_Y());
  // }

  // Reset every minute of uptime
  frameIndex++;
  if (frameIndex == 1200) {
    frameIndex = 0;
  }
}