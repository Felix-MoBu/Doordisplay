#include <Wire.h>

#define CST816_ADDR 0x15

#define TOUCH_SDA 6
#define TOUCH_SCL 7
#define TOUCH_INT 5
#define TOUCH_RST 13

static int touch_last_x = -1;
static int touch_last_y = -1;
static bool touch_pressed = false;

void Touch_Init() {  // CST816_Init
  Wire.begin(TOUCH_SDA, TOUCH_SCL);
  Wire.setClock(400000);

  pinMode(TOUCH_RST, OUTPUT);
  digitalWrite(TOUCH_RST, LOW);
  delay(50);
  digitalWrite(TOUCH_RST, HIGH);
  delay(100);

  pinMode(TOUCH_INT, INPUT);

  Serial.println("CST816 init done");
}

bool Touch_Update() {
  uint8_t data[8];

  Wire.beginTransmission(0x15);
  Wire.write(0x00);
  if (Wire.endTransmission() != 0) {
    return false;
  }

  Wire.requestFrom(0x15, 8);
  if (Wire.available() < 8) {
    return false;
  }

  for (int i = 0; i < 8; i++) {
    data[i] = Wire.read();
  }

  touch_pressed = data[2] != 0;

  if (touch_pressed) {
    int x_raw = data[4];
    int y_raw = data[6];

    touch_last_x = map(x_raw, 0, 255, 0, 240);
    touch_last_y = map(y_raw, 0, 255, 0, 240);
  }

  return true;
}

bool Touch_IsPressed() {
  Touch_Update();
  return touch_pressed;
}

int Touch_GetLocation_X() {
  return touch_last_x;
}

int Touch_GetLocation_Y() {
  return touch_last_y;
}
