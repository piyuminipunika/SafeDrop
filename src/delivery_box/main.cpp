#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Keypad.h>

#include "../shared/wifi.h"
#include "../shared/config.h"

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ==================================================
// ESP32-CAM CONFIGURATION
// ==================================================
const char* camIP = "10.174.8.90";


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
// OLED CONFIGURATION
// ==================================================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

#define OLED_SDA 18
#define OLED_SCL 5

Adafruit_SSD1306 display(
    SCREEN_WIDTH,
    SCREEN_HEIGHT,
    &Wire,
    -1
);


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

byte pin_row[ROW_NUM] =
{
    K1, K2, K3, K4
};

byte pin_column[COLUMN_NUM] =
{
    K5, K6, K7
};

Keypad keypad = Keypad(
    makeKeymap(keys),
    pin_row,
    pin_column,
    ROW_NUM,
    COLUMN_NUM
);


// ==================================================
// OTP VARIABLE
// ==================================================
String enteredOTP = "";


// ==================================================
// OLED DISPLAY FUNCTIONS
// ==================================================

// Main OTP entry screen
void showOTP()
{
    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);

    // Title
    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("SMART DELIVERY SAFE BOX");

    // Separator line
    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    // Instruction
    display.setCursor(0, 20);
    display.println("Enter 6 Digit OTP:");

    // Show actual OTP digits
    display.setTextSize(2);
    display.setCursor(0, 40);
    display.println(enteredOTP);

    display.display();
}


// Message display function
void showMessage(String line1, String line2 = "")
{
    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(1);

    display.setCursor(0, 5);
    display.println("SMART DELIVERY SAFE BOX");

    display.drawLine(0, 17, 127, 17, SSD1306_WHITE);

    display.setTextSize(1);

    display.setCursor(0, 28);
    display.println(line1);

    if (line2 != "")
    {
        display.setCursor(0, 45);
        display.println(line2);
    }

    display.display();
}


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

    // OLED
    showMessage("ACCESS GRANTED!", "Door Unlocked");

    digitalWrite(LOCK_CTRL, HIGH);

    digitalWrite(LOCK_RED_LED, LOW);
    digitalWrite(LOCK_GREEN_LED, HIGH);


    // ==================================================
    // CAMERA TRIGGER
    // ==================================================

    Serial.println("Triggering ESP32-CAM over Wi-Fi...");

    if (WiFi.status() == WL_CONNECTED)
    {
        HTTPClient camHttp;

        String triggerUrl =
            String("http://") +
            camIP +
            "/capture?eventId=" +
            eventId;

        Serial.println("Calling: " + triggerUrl);

        camHttp.begin(triggerUrl);

        int httpResponseCode =
            camHttp.GET();

        if (httpResponseCode > 0)
        {
            Serial.print("Camera Triggered. HTTP Code: ");
            Serial.println(httpResponseCode);
        }
        else
        {
            Serial.print("Failed to reach camera. Error: ");
            Serial.println(httpResponseCode);
        }

        camHttp.end();
    }
    else
    {
        Serial.println(
            "WiFi disconnected, cannot trigger camera."
        );
    }


    // ==================================================
    // DOOR OPEN TIME
    // ==================================================

    delay(5000);


    // ==================================================
    // LOCK AGAIN
    // ==================================================

    digitalWrite(LOCK_CTRL, LOW);

    digitalWrite(LOCK_GREEN_LED, LOW);
    digitalWrite(LOCK_RED_LED, HIGH);


    Serial.println();
    Serial.println("================================");
    Serial.println("DOOR LOCKED AGAIN");
    Serial.println("================================");

    showMessage("DOOR LOCKED", "Enter New OTP");

    delay(2000);

    enteredOTP = "";

    showOTP();
}


// ==================================================
// OTP VERIFICATION
// ==================================================
void verifyOTP(String otpCode)
{
    // Show verification screen
    showMessage("Verifying OTP...", "Please wait");


    // ==================================================
    // WIFI CHECK
    // ==================================================

    if (WiFi.status() != WL_CONNECTED)
    {
        Serial.println("WiFi Disconnected");

        digitalWrite(WIFI_GREEN_LED, LOW);
        digitalWrite(WIFI_RED_LED, HIGH);

        showMessage("WiFi Disconnected", "Cannot verify OTP");

        delay(2000);

        showOTP();

        return;
    }


    digitalWrite(WIFI_RED_LED, LOW);
    digitalWrite(WIFI_GREEN_LED, HIGH);


    // ==================================================
    // TLS CLIENT
    // ==================================================

    Serial.print("Free heap before TLS: ");
    Serial.println(ESP.getFreeHeap());

    WiFiClientSecure client;

    client.setInsecure();

    client.setHandshakeTimeout(15);


    // ==================================================
    // HTTP CLIENT
    // ==================================================

    HTTPClient http;

    http.setConnectTimeout(15000);

    http.setTimeout(15000);


    Serial.println();
    Serial.println("Connecting to API...");

    Serial.println(serverUrl);


    if (!http.begin(client, serverUrl))
    {
        Serial.println(
            "http.begin() Failed (bad URL or client setup)"
        );

        showMessage("Connection Error", "Try Again");

        delay(2000);

        showOTP();

        return;
    }


    // ==================================================
    // HEADERS
    // ==================================================

    http.addHeader(
        "Content-Type",
        "application/json"
    );

    http.addHeader(
        "x-device-id",
        deviceId
    );

    http.addHeader(
        "x-device-api-key",
        deviceApiKey
    );


    // ==================================================
    // CREATE JSON PAYLOAD
    // ==================================================

    String payload =
        "{\"code\":\"" +
        otpCode +
        "\"}";


    Serial.println("Sending OTP:");

    Serial.println(payload);


    // ==================================================
    // SEND OTP
    // ==================================================

    int httpCode =
        http.POST(payload);


    Serial.print("HTTP Code: ");

    Serial.println(httpCode);


    // ==================================================
    // TRANSPORT ERROR
    // ==================================================

    if (httpCode <= 0)
    {
        Serial.print("Transport-level error: ");

        Serial.println(
            http.errorToString(httpCode)
        );

        Serial.print(
            "Free heap after failed TLS attempt: "
        );

        Serial.println(
            ESP.getFreeHeap()
        );

        http.end();

        showMessage(
            "Network Error",
            "Try Again"
        );

        delay(2000);

        showOTP();

        return;
    }


    // ==================================================
    // SERVER RESPONSE
    // ==================================================

    String response =
        http.getString();


    Serial.println("Server Response:");

    Serial.println(response);


    // ==================================================
    // VALID OTP
    // ==================================================

    if (
        response.indexOf(
            "\"unlock\":true"
        ) >= 0
    )
    {
        String eventId = "";


        // Find event ID
        int eventIdStart =
            response.indexOf(
                "\"event\":{\"id\":\""
            );


        if (eventIdStart >= 0)
        {
            eventIdStart += 15;

            int eventIdEnd =
                response.indexOf(
                    "\"",
                    eventIdStart
                );

            eventId =
                response.substring(
                    eventIdStart,
                    eventIdEnd
                );

            Serial.println(
                "Extracted Event ID: " +
                eventId
            );
        }
        else
        {
            Serial.println(
                "Warning: unlock is true, "
                "but no eventId found."
            );
        }


        // Close HTTP connection
        http.end();


        // Unlock
        unlockDoor(eventId);

        return;
    }


    // ==================================================
    // INVALID OTP
    // ==================================================

    else
    {
        Serial.println();

        Serial.println(
            "================================"
        );

        Serial.println("ACCESS DENIED");

        Serial.println(
            "INVALID OR EXPIRED OTP"
        );

        Serial.println(
            "================================"
        );


        // OLED
        showMessage(
            "ACCESS DENIED!",
            "Invalid/Expired OTP"
        );

        delay(2500);
    }


    http.end();

    enteredOTP = "";

    showOTP();
}


// ==================================================
// SETUP
// ==================================================
void setup()
{
    Serial.begin(115200);


    // ==================================================
    // GPIO SETUP
    // ==================================================

    pinMode(LOCK_CTRL, OUTPUT);

    pinMode(REED_PIN, INPUT);


    pinMode(
        LOCK_RED_LED,
        OUTPUT
    );

    pinMode(
        LOCK_GREEN_LED,
        OUTPUT
    );

    pinMode(
        WIFI_RED_LED,
        OUTPUT
    );

    pinMode(
        WIFI_GREEN_LED,
        OUTPUT
    );


    // ==================================================
    // INITIAL STATES
    // ==================================================

    digitalWrite(
        LOCK_CTRL,
        LOW
    );


    digitalWrite(
        LOCK_RED_LED,
        HIGH
    );

    digitalWrite(
        LOCK_GREEN_LED,
        LOW
    );


    digitalWrite(
        WIFI_RED_LED,
        HIGH
    );

    digitalWrite(
        WIFI_GREEN_LED,
        LOW
    );


    // ==================================================
    // OLED INITIALIZATION
    // ==================================================

    Wire.begin(
        OLED_SDA,
        OLED_SCL
    );


    if (
        !display.begin(
            SSD1306_SWITCHCAPVCC,
            0x3C
        )
    )
    {
        Serial.println(
            "OLED not found!"
        );

        while (true)
        {
        }
    }


    // Startup message
    showMessage(
        "Starting System...",
        "Please Wait"
    );


    // ==================================================
    // WIFI CONNECTION
    // ==================================================

    connectWiFi();


    if (
        WiFi.status() ==
        WL_CONNECTED
    )
    {
        digitalWrite(
            WIFI_RED_LED,
            LOW
        );

        digitalWrite(
            WIFI_GREEN_LED,
            HIGH
        );

        showMessage(
            "WiFi Connected!",
            "Ready for OTP"
        );

        delay(1500);
    }
    else
    {
        showMessage(
            "WiFi Not Connected",
            "Check Network"
        );

        delay(2000);
    }


    // ==================================================
    // SERIAL INFORMATION
    // ==================================================

    Serial.println();

    Serial.println(
        "================================"
    );

    Serial.println(
        "SMART DELIVERY SAFE BOX"
    );

    Serial.println(
        "================================"
    );

    Serial.println(
        "Enter 6 Digit OTP"
    );

    Serial.println(
        "# = Submit"
    );

    Serial.println(
        "* = Clear"
    );


    // ==================================================
    // SHOW OTP SCREEN
    // ==================================================

    showOTP();
}


// ==================================================
// LOOP
// ==================================================
void loop()
{
    char key =
        keypad.getKey();


    if (key)
    {
        Serial.print(
            "Key Pressed: "
        );

        Serial.println(
            key
        );


        // ==================================================
        // CLEAR OTP
        // ==================================================

        if (key == '*')
        {
            enteredOTP = "";

            Serial.println(
                "OTP Cleared"
            );

            showMessage(
                "OTP Cleared",
                "Enter Again"
            );

            delay(800);

            showOTP();
        }


        // ==================================================
        // SUBMIT OTP
        // ==================================================

        else if (key == '#')
        {
            if (
                enteredOTP.length() == 6
            )
            {
                verifyOTP(
                    enteredOTP
                );
            }
            else
            {
                Serial.println(
                    "OTP Must Be 6 Digits"
                );

                showMessage(
                    "OTP Must Be",
                    "6 Digits"
                );

                delay(1500);

                showOTP();
            }

            // Clear after verification
            enteredOTP = "";
        }


        // ==================================================
        // OTP DIGIT
        // ==================================================

        else if (
            key >= '0' &&
            key <= '9'
        )
        {
            if (
                enteredOTP.length() < 6
            )
            {
                enteredOTP += key;


                Serial.print(
                    "Current OTP: "
                );

                Serial.println(
                    enteredOTP
                );


                // Update OLED
                showOTP();
            }
        }
    }
}