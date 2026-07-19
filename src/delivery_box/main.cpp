#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Keypad.h>
#include "../shared/wifi.h"
#include "../shared/config.h"

// ==================================================
// ESP32-CAM CONFIGURATION (Add to your config.h later)
// ==================================================
const char* camIP = "10.174.8.90"; // IMPORTANT: Replace with the actual local IP of your ESP32-CAM

// ==================================================
// KEYPAD PINS
// ==================================================
#define K1 4
#define K2 23
#define K3 32
#define K4 33
#define K5 25
#define K6 26
#define K7 27

// ==================================================
// SOLENOID CONTROL PIN
// ==================================================
#define LOCK_CTRL 15

// ==================================================
// REED SWITCH PIN
// ==================================================
#define REED_PIN 34

// ==================================================
// STATUS LED PINS
// ==================================================
#define LOCK_RED_LED    12
#define LOCK_GREEN_LED  21
#define WIFI_RED_LED    14
#define WIFI_GREEN_LED  19

// ==================================================
// KEYPAD SETUP
// ==================================================
const int ROW_NUM = 4;
const int COLUMN_NUM = 3;

char keys[ROW_NUM][COLUMN_NUM] =
{
  {'1','2','3'},
  {'4','5','6'},
  {'7','8','9'},
  {'*','0','#'}
};

byte pin_row[ROW_NUM] = {K1, K2, K3, K4};
byte pin_column[COLUMN_NUM] = {K5, K6, K7};

Keypad keypad =
Keypad(makeKeymap(keys),
       pin_row,
       pin_column,
       ROW_NUM,
       COLUMN_NUM);

// ==================================================
// OTP BUFFER
// ==================================================
String enteredOTP = "";

// ==================================================
// SOLENOID UNLOCK & CAMERA TRIGGER FUNCTION
// ==================================================
void unlockDoor(String eventId)
{
  Serial.println();
  Serial.println("================================");
  Serial.println("ACCESS GRANTED");
  Serial.println("UNLOCKING SOLENOID...");
  Serial.println("================================");

  digitalWrite(LOCK_CTRL, HIGH);
  digitalWrite(LOCK_RED_LED, LOW);
  digitalWrite(LOCK_GREEN_LED, HIGH);

  // --- NEW WI-FI CAMERA TRIGGER LOGIC ---
  Serial.println("Triggering ESP32-CAM over Wi-Fi...");
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient camHttp;
    String triggerUrl = String("http://") + camIP + "/capture?eventId=" + eventId;
    
    Serial.println("Calling: " + triggerUrl);
    camHttp.begin(triggerUrl);
    
    int httpResponseCode = camHttp.GET();
    
    if (httpResponseCode > 0) {
      Serial.print("Camera Triggered. HTTP Code: ");
      Serial.println(httpResponseCode);
    } else {
      Serial.print("Failed to reach camera. Error: ");
      Serial.println(httpResponseCode);
    }
    camHttp.end();
  } else {
    Serial.println("WiFi disconnected, cannot trigger camera.");
  }
  // --------------------------------------

  delay(5000);

  digitalWrite(LOCK_CTRL, LOW);
  digitalWrite(LOCK_GREEN_LED, LOW);
  digitalWrite(LOCK_RED_LED, HIGH);

  Serial.println();
  Serial.println("================================");
  Serial.println("DOOR LOCKED AGAIN");
  Serial.println("================================");
}

// ==================================================
// OTP VERIFICATION
// ==================================================
void verifyOTP(String otpCode)
{
  if (WiFi.status() != WL_CONNECTED)
  {
      Serial.println("WiFi Disconnected");

      digitalWrite(WIFI_GREEN_LED, LOW);
      digitalWrite(WIFI_RED_LED, HIGH);

      return;
  }
  digitalWrite(WIFI_RED_LED, LOW);
  digitalWrite(WIFI_GREEN_LED, HIGH);

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;

  Serial.println();
  Serial.println("Connecting to Railway API...");

  if (!http.begin(client, serverUrl))
  {
    Serial.println("Connection Failed");
    return;
  }

  http.addHeader("Content-Type", "application/json");
  http.addHeader("x-device-id", deviceId);
  http.addHeader("x-device-api-key", deviceApiKey);

  String payload = "{\"code\":\"" + otpCode + "\"}";

  Serial.println("Sending OTP:");
  Serial.println(payload);

  int httpCode = http.POST(payload);

  Serial.print("HTTP Code: ");
  Serial.println(httpCode);

  String response = http.getString();

  Serial.println("Server Response:");
  Serial.println(response);

  // --- UPDATED JSON PARSING LOGIC ---
  if (response.indexOf("\"unlock\":true") >= 0)
  {
    String eventId = "";
    
    // Look for the exact string pattern from your NestJS response
    int eventIdStart = response.indexOf("\"event\":{\"id\":\""); 
    
    if (eventIdStart >= 0) {
      eventIdStart += 15; // Move index past the 15 characters of `"event":{"id":"`
      int eventIdEnd = response.indexOf("\"", eventIdStart);
      eventId = response.substring(eventIdStart, eventIdEnd);
      Serial.println("Extracted Event ID: " + eventId);
    } else {
      Serial.println("Warning: unlock is true, but no eventId found in response.");
    }

    unlockDoor(eventId);
  }
  else
  {
    Serial.println();
    Serial.println("================================");
    Serial.println("ACCESS DENIED");
    Serial.println("INVALID OR EXPIRED OTP");
    Serial.println("================================");
  }

  http.end();
}

// ==================================================
// SETUP
// ==================================================
void setup()
{
  Serial.begin(115200);
  
  // UART Serial2 is no longer needed for the camera
  // Serial2.begin(115200); 

  pinMode(LOCK_CTRL, OUTPUT);
  pinMode(REED_PIN, INPUT);
  
  pinMode(LOCK_RED_LED, OUTPUT);
  pinMode(LOCK_GREEN_LED, OUTPUT);
  pinMode(WIFI_RED_LED, OUTPUT);
  pinMode(WIFI_GREEN_LED, OUTPUT);

  digitalWrite(LOCK_CTRL, LOW);
  
  // Initial LED states
  digitalWrite(LOCK_RED_LED, HIGH);
  digitalWrite(LOCK_GREEN_LED, LOW);
  digitalWrite(WIFI_RED_LED, HIGH);
  digitalWrite(WIFI_GREEN_LED, LOW);

  connectWiFi();
  
  if (WiFi.status() == WL_CONNECTED)
  {
      digitalWrite(WIFI_RED_LED, LOW);
      digitalWrite(WIFI_GREEN_LED, HIGH);
  }

  Serial.println();
  Serial.println("================================");
  Serial.println("SMART DELIVERY SAFE BOX");
  Serial.println("================================");
  Serial.println("Enter 6 Digit OTP");
  Serial.println("# = Submit");
  Serial.println("* = Clear");
}

// ==================================================
// LOOP
// ==================================================
void loop()
{
  char key = keypad.getKey();

  if (key)
  {
    Serial.print("Key Pressed: ");
    Serial.println(key);

    if (key == '*')
    {
      enteredOTP = "";
      Serial.println("OTP Cleared");
    }

    else if (key == '#')
    {
      if (enteredOTP.length() == 6)
      {
        verifyOTP(enteredOTP);
      }
      else
      {
        Serial.println("OTP Must Be 6 Digits");
      }

      enteredOTP = "";
    }

    else
    {
      if (enteredOTP.length() < 6)
      {
        enteredOTP += key;

        Serial.print("Current OTP: ");
        Serial.println(enteredOTP);
      }
    }
  }


}