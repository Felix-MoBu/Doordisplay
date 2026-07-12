#include <EEPROM.h>

#define EEPROM_SIZE 128 // Reserviert 128 Byte im Flash
int SERVER_IP_0 = 0;  // 4
int SERVER_IP_1 = 4;  // 4


bool eeprom_initialize()
{
  if (!EEPROM.begin(EEPROM_SIZE)) {
    Serial.println("Initialisierung fehlgeschlagen!");
    return false;
  }
  return true;
}

char eeprom_read_char(int address) {
  if (EEPROM_SIZE < address + 1) {
    Serial.println("EEPROM read byte outside of memory protected! (Address: " + String(address) + ")");
    return 0;
  }
  return EEPROM.readChar(address);
}

unsigned long eeprom_read_long(int address) {
  if (EEPROM_SIZE < address + 4) {
    Serial.println("EEPROM read long outside of memory protected! (Address: " + String(address) + ")");
    return 0;
  }
  return EEPROM.readLong(address);
}

int eeprom_read_int(int address) {
  if (EEPROM_SIZE < address + 16) {
    Serial.println("EEPROM read int outside of memory protected! (Address: " + String(address) + ")");
    return 0;
  }
  return EEPROM.readInt(address);
}

bool eeprom_write_cahr(int address, char data) {
  if (EEPROM_SIZE < address + 1) {
    Serial.println();
    return false;
  }
  EEPROM.writeChar(address, data);
  EEPROM.commit();
  return true;
}

bool eeprom_write_int(int address, int data) {
  if (EEPROM_SIZE < address + 16) {
    Serial.println();
    return false;
  }
  EEPROM.writeInt(address, data);
  EEPROM.commit();
  return true;
}

bool eeprom_write_long(int address, unsigned long data) {
  if (EEPROM_SIZE < address + 16) {
    Serial.println();
    return false;
  }
  EEPROM.writeLong(address, data);
  EEPROM.commit();
  return true;
}