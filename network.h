#include "IPAddress.h"
#include "HardwareSerial.h"
#include <time.h>
#include <HTTPClient.h>
//#include <ESP32Ping.h>
#include <ArduinoJson.h>

const char *ssid = "WLAN-0B7C28";
const char *password = "8307877369832503";
const char *hostname = "doordisplay";
const char *serverName = "192.168.178.21";
const IPAddress serverIP = IPAddress(192, 168, 178, 21);
const char *eventPath = ":8000/next_event";

// Current time
unsigned long currentTime = millis();
// Previous time
unsigned long previousTime = 0; 
// Define timeout time in milliseconds (example: 2000ms = 2s)
const long timeoutTime = 2000;

char bootTime[40];
String header;

WiFiServer server(80);

void setupWiFi() {
  //WiFi.setHostname(hostname);
  WiFi.begin(ssid, password);

  Serial.println("\nConnecting to Wi-Fi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected to the Wi-Fi network");
  Serial.print("Local IP: ");
  Serial.println(WiFi.localIP());

  server.begin();
  //eeprom_write_long(SERVER_IP_0, serverIP);
}

String longToIp(unsigned long ipLong) {
  byte octet1 = ipLong & 0xFF;
  byte octet2 = (ipLong >> 8) & 0xFF;
  byte octet3 = (ipLong >> 16) & 0xFF;
  byte octet4 = (ipLong >> 24) & 0xFF;

  // Prints the IP in traditional "x.x.x.x" format
  return String(octet1) + "." + String(octet2) + "." + String(octet3) + "." + String(octet4);
}

void server_listen() {
   WiFiClient client = server.available();   // Listen for incoming clients

   if (client) {
    currentTime = millis();
    previousTime = currentTime;
    Serial.println("New Client.");          // print a message out in the serial port
    String currentLine = "";                // make a String to hold incoming data from the client
    while (client.connected() && currentTime - previousTime <= timeoutTime) {  // loop while the client's connected
      currentTime = millis();
      if (client.available()) {             // if there's bytes to read from the client,
        char c = client.read();             // read a byte, then
        Serial.write(c);                    // print it out the serial monitor
        header += c;
        if (c == '\n') {                    // if the byte is a newline character
          // if the current line is blank, you got two newline characters in a row.
          // that's the end of the client HTTP request, so send a response:
          if (currentLine.length() == 0) {
            // HTTP headers always start with a response code (e.g. HTTP/1.1 200 OK)
            // and a content-type so the client knows what's coming, then a blank line:
            client.println("HTTP/1.1 200 OK");
            client.println("Content-type:text/html");
            client.println("Connection: close");
            client.println();

            client.println("<!DOCTYPE html><html>");
            client.println("<head><title>Doordisplay config</title></head>");
            client.println("<body><h1>Doordisplay</h1>");
            client.println("<p>Last boot: ");
            client.println(bootTime);
            client.println("</p><p>Server 0: <input type='text' value='");
            client.println(longToIp(eeprom_read_long(SERVER_IP_0)));
            client.println("'/></p>");
            client.println("<p>Server 1: <input type='text' value=' ");
            client.println(longToIp(eeprom_read_long(SERVER_IP_1)));
            client.println("'/></p>");
            client.println("<br>");
            client.println("<input type='submit' value='Speichern'/>");
            client.println("</body></html>");
            
            // The HTTP response ends with another blank line
            client.println();
            break;
          } else { // if you got a newline, then clear currentLine
            currentLine = "";
          }
        } else if (c != '\r') {  // if you got anything else but a carriage return character,
          currentLine += c;      // add it to the end of the currentLine
        }
      }
    }
    // Clear the header variable
    header = "";
    // Close the connection
    client.stop();
   }
}

// char* getAvailableServer() {
//   String serverAddress0 = longToIp(eeprom_read_long(SERVER_IP_0))
//   if (Ping.ping(serverAddress0)) {
//     retrun serverAddress0;
//   }
//     String serverAddress1 = longToIp(eeprom_read_long(SERVER_IP_1))
//   if (Ping.ping(serverAddress1)) {
//     retrun serverAddress1;
//   }
//   return "";
// }

static String nextEvent = "";
static long nextEventStart = 0;

bool getEvent() {
  if(!WiFi.status()== WL_CONNECTED) {
    Serial.println("WiFi not connected -> can not get new Events");
    return false;
  }    
  HTTPClient http;
  String serverPath = "http://" + String(serverName) + String(eventPath);

  http.begin(serverPath.c_str());
  Serial.println(serverPath.c_str());

  // Send HTTP GET request
  int httpResponseCode = http.GET();
  if (httpResponseCode>0) {
    Serial.print("HTTP Response code: ");
    Serial.println(httpResponseCode);
    StaticJsonDocument<200> doc;
    DeserializationError error = deserializeJson(doc, http.getString());

  // Test if parsing succeeds.
  if (error) {
    Serial.print(F("deserializeJson() failed: "));
    Serial.println(error.f_str());
    return false;
  }

    const char* summary = doc["summary"];
    nextEvent = String(summary);
    Serial.println(nextEvent);
    nextEventStart = doc["start"].as<long>();
    //String payload = http.getString();
  }
  else {
    Serial.print("Error code: ");
    Serial.println(httpResponseCode);
  }
  // Free resources
  http.end();
  return true;
}


