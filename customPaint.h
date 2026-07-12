#include "display.h"

LGFX tft;

void drawLine3(uint16_t x0, uint16_t y0, uint16_t x1, uint16_t y1, uint16_t color) {
  int distX = abs(x0 - x1);
  int distY = abs(y0 - y1);
  if (distX < distY) {
    tft.drawLine(x0 - 1, y0, x1 - 1, y1, color);
    tft.drawLine(x0 + 1, y0, x1 + 1, y1, color);
  } else {
    tft.drawLine(x0, y0 - 1, x1, y1 - 1, color);
    tft.drawLine(x0, y0 + 1, x1, y1 + 1, color);
  }
  tft.drawLine(x0, y0, x1, y1, color);
}

void drawCircle3(uint16_t x0, uint16_t y0, uint16_t r, uint16_t color) {
  tft.drawCircle(x0, y0, r - 1, color);
  tft.drawCircle(x0, y0, r, color);
  tft.drawCircle(x0, y0, r + 1, color);
}

void paintBin(String text, int color) {
  // Mülltonne
  text = " " + text + " ";
  int textLength = text.length();
  int textStart = (240 - (12 * textLength)) / 2;  //Font16!!!

  int lineColor = TFT_WHITE;
  if (color == TFT_YELLOW) {
    lineColor = TFT_BLACK;
  }

  tft.fillScreen(color);
  tft.setTextColor(TFT_WHITE);
  tft.fillRect(0, 185, 240, 240, TFT_BLACK);
  tft.drawString(text.c_str(), textStart, 190, 4);
  drawLine3(75, 60, 163, 60, lineColor);
  drawLine3(159, 60, 150, 153, lineColor);
  drawLine3(131, 173, 91, 173, lineColor);
  drawLine3(91, 173, 81, 60, lineColor);
  drawLine3(163, 60, 91, 10, lineColor);
  drawCircle3(144, 166, 15, lineColor);
}

void paintTick(String text = "", bool newTick = true) {
  // Haken
  int textLength = text.length();
  int textStart = (240 - (12 * textLength)) / 2;  //Font16!!!
  if (newTick) {
    tft.fillScreen(TFT_BLACK);
    tft.setTextColor(TFT_WHITE);
    drawLine3(70, 118, 106, 154, TFT_GREEN);
    drawLine3(106, 154, 170, 90, TFT_GREEN);
  } else {
      tft.fillRect(0, 185, 240, 240, TFT_BLACK);
  }
  tft.drawString(text.c_str(), textStart, 190, 4);
}

void paintWindow() {
  // WINDOW OPEN
  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.drawString("Fenster", 75, 20, 4);
  tft.drawString("offen!", 90, 200, 4);

  drawLine3(38, 45, 192, 45, TFT_WHITE);
  drawLine3(192, 45, 192, 75, TFT_WHITE);
  drawLine3(192, 145, 192, 189, TFT_WHITE);
  drawLine3(192, 189, 38, 189, TFT_WHITE);
  drawLine3(38, 189, 38, 45, TFT_WHITE);

  drawLine3(50, 57, 181, 57, TFT_WHITE);
  drawLine3(181, 57, 181, 75, TFT_WHITE);
  drawLine3(181, 178, 50, 178, TFT_WHITE);
  drawLine3(50, 178, 50, 57, TFT_WHITE);

  drawLine3(80, 75, 212, 75, TFT_WHITE);
  drawLine3(212, 75, 181, 178, TFT_WHITE);
  drawLine3(50, 178, 80, 75, TFT_WHITE);

  drawLine3(65, 125, 197, 125, TFT_WHITE);
  drawLine3(145, 75, 119, 178, TFT_WHITE);
}

void paintError(String text1, String text2 = "") {
  text1 = " " + text1 + " ";
  text2 = " " + text2 + " ";
  int text1Length = text1.length();
  int text1Start = (240 - (11 * text1Length)) / 2;  //Font16!!!
  int text2Length = text2.length();
  int text2Start = (240 - (11 * text2Length)) / 2;  //Font16!!!

  tft.fillScreen(TFT_RED);
  tft.setTextColor(TFT_BLACK);
  drawLine3(120, 20, 120, 60, TFT_BLACK);
  drawLine3(119, 70, 121, 70, TFT_BLACK);
  tft.drawString("Fehler:", 75, 90, 4);
  tft.drawString(text1.c_str(), text1Start, 110, 4);
  tft.drawString(text2.c_str(), text2Start, 130, 4);
}

void paintText(String text) {
  text = " " + text + " ";
  int textLength = text.length();
  int textStart = (240 - (11 * textLength)) / 2;  //Font16!!!

  tft.fillScreen(TFT_BLACK);
  tft.setTextColor(TFT_WHITE);
  tft.drawString(text.c_str(), textStart, 110, 4);
}

void clearScreen() {
  tft.fillScreen(TFT_BLACK);
}



static float ringAngle = 90.0f;

void Ring_Reset() {
  const int cx = 120;
  const int cy = 120;
  const int radius = 118;

  for (int angle = ringAngle; angle > 90; angle--) {
    float rad = angle * DEG_TO_RAD;

    int x = cx + cos(rad) * radius;
    int y = cy + sin(rad) * radius;

    tft.fillCircle(x, y, 3, TFT_BLACK);
    delay(2);
  }
  ringAngle = 90.0f;
}

bool Ring_DrawNextFrame() {
  const int cx = 120;
  const int cy = 120;
  const int radius = 118;

  if (ringAngle > 360) {
    return true;
  }

  for (int angle = ringAngle; angle < ringAngle + 90; angle++) {
    float rad = angle * DEG_TO_RAD;

    int x = cx + cos(rad) * radius;
    int y = cy + sin(rad) * radius;

    tft.fillCircle(x, y, 3, TFT_GREEN);
    delay(2);
  }

  ringAngle += 90;

  return false;
}
