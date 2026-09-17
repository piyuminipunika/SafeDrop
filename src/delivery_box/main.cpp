#include <Arduino.h>
#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Keypad.h>
#include "esp_sleep.h"
#include "driver/rtc_io.h"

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
// DEEP SLEEP CONFIGURATION
// ==================================================

// Push button connected between GPIO13 and GND
#define WAKEUP_PIN 13

// Go to deep sleep after 1 minute without activity
const unsigned long IDLE_TIME = 60UL * 1000UL;

// Stores the last time the user interacted with the device
unsigned long lastActivityTime = 0;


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

void showOTP()
{
    display.clearDisplay();

    display.setTextColor(SSD1306_WHITE);

    display.setTextSize(1);
    display.setCursor(0, 0);
    display.println("SMART DELIVERY SAFE BOX");

    display.drawLine(0, 12, 127, 12, SSD1306_WHITE);

    display.setCursor(0, 20);
    display.println("Enter 6 Digit OTP:");

    display.setTextSize(2);
    display.setCursor(0, 40);
    display.println(enteredOTP);

    display.display();
}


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
// DEEP SLEEP FUNCTIONS
// ==================================================

void prepareForDeepSleep()
{
    Serial.println();
    Serial.println("================================");
    Serial.println("NO ACTIVITY DETECTED");
    Serial.println("PREPARING FOR DEEP SLEEP...");
    Serial.println("================================");

    // Make sure the solenoid is OFF before sleeping
    digitalWrite(LOCK_CTRL, LOW);

    // Keep lock indicator in locked state
    digitalWrite(LOCK_GREEN_LED, LOW);
    digitalWrite(LOCK_RED_LED, HIGH);

    // Turn off WiFi LEDs
    digitalWrite(WIFI_RED_LED, LOW);
    digitalWrite(WIFI_GREEN_LED, LOW);

    // Clear and turn off OLED
    display.clearDisplay();
    display.display();

    display.ssd1306_command(SSD1306_DISPLAYOFF);

    delay(100);
}


void enterDeepSleep()
{
    prepareForDeepSleep();

    Serial.println();
    Serial.println("================================");
    Serial.println("CONFIGURING GPIO13 WAKE-UP");
    Serial.println("================================");

    // GPIO13 is connected to the external wake-up circuit
    //
    // Button released:
    // GPIO13 = LOW because of 10k pulldown
    //
    // Button pressed:
    // 3.3V -> Button -> GPIO13
    // GPIO13 = HIGH
    //
    // Therefore ESP32 will wake when GPIO13 becomes HIGH.

    rtc_gpio_init(GPIO_NUM_13);

    rtc_gpio_set_direction(
        GPIO_NUM_13,
        RTC_GPIO_MODE_INPUT_ONLY
    );

    // Disable internal pull-up
    rtc_gpio_pullup_dis(GPIO_NUM_13);

    // Enable internal pulldown as an additional safety measure
    // External 10k pulldown is already present.
    rtc_gpio_pulldown_en(GPIO_NUM_13);

    // Wake when GPIO13 becomes HIGH
    esp_sleep_enable_ext0_wakeup(
        GPIO_NUM_13,
        1
    );

    Serial.println("Wake-up configured.");
    Serial.println("GPIO13 -> Wake Button");
    Serial.println("10k pulldown -> GND");
    Serial.println("Button -> 3.3V");
    Serial.println("Wake condition: GPIO13 HIGH");

    Serial.println();
    Serial.println("ESP32 ENTERING DEEP SLEEP NOW...");

    Serial.flush();

    delay(500);

    esp_deep_sleep_start();
}


// ==================================================
// CHECK WAKE-UP REASON
// ==================================================

void printWakeupReason()
{
    esp_sleep_wakeup_cause_t wakeupReason =
        esp_sleep_get_wakeup_cause();

    Serial.println();

    switch (wakeupReason)
    {
        case ESP_SLEEP_WAKEUP_EXT0:

            Serial.println("================================");
            Serial.println("WAKE-UP SOURCE: PUSH BUTTON");
            Serial.println("GPIO13 became HIGH");
            Serial.println("================================");

            break;

        case ESP_SLEEP_WAKEUP_TIMER:

            Serial.println("================================");
            Serial.println("WAKE-UP SOURCE: TIMER");
            Serial.println("================================");

            break;

        case ESP_SLEEP_WAKEUP_UNDEFINED:

            Serial.println("================================");
            Serial.println("NORMAL POWER ON / RESET");
            Serial.println("================================");

            break;

        default:

            Serial.print("Wake-up reason: ");
            Serial.println(wakeupReason);

            break;
    }
}


// ==================================================
// SOLENOID UNLOCK & CAMERA TRIGGER FUNCTION
// ==================================================

void unlockDoor(String eventId)
{
    // User activity has happened
    lastActivityTime = millis();

    Serial.println();
    Serial.println("================================");
    Serial.println("ACCESS GRANTED");
    Serial.println("UNLOCKING SOLENOID...");
    Serial.println("================================");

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

    // Reset idle timer after completing unlock operation
    lastActivityTime = millis();
}


// ==================================================
// OTP VERIFICATION
// ==================================================

void verifyOTP(String otpCode)
{
    // User activity
    lastActivityTime = millis();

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

        // Reset timer
        lastActivityTime = millis();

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

        lastActivityTime = millis();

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

        lastActivityTime = millis();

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

    // Reset idle timer
    lastActivityTime = millis();
}


// ==================================================
// SETUP
// ==================================================

void setup()
{
    Serial.begin(115200);

    delay(500);


    // ==================================================
    // CHECK WHY ESP32 STARTED
    // ==================================================

    printWakeupReason();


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
    // WAKE-UP BUTTON
    // ==================================================

    // Button is connected:
    //
    // GPIO13 ---- PUSH BUTTON ---- GND
    //
    // Internal pull-up is used.
    pinMode(WAKEUP_PIN, INPUT);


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


    // Turn OLED display back ON
    // This is important after waking from deep sleep.
    display.ssd1306_command(SSD1306_DISPLAYON);


    // ==================================================
    // STARTUP MESSAGE
    // ==================================================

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

    Serial.println(
        "Deep Sleep: 1 minute inactivity"
    );

    Serial.println(
        "Wake Button: GPIO13"
    );


    // ==================================================
    // SHOW OTP SCREEN
    // ==================================================

    showOTP();


    // ==================================================
    // START IDLE TIMER
    // ==================================================

    // IMPORTANT:
    // Start counting only after setup/WiFi is complete.
    // Otherwise WiFi connection time could count as
    // user inactivity.
    lastActivityTime = millis();

    Serial.println();
    Serial.println("System READY.");
    Serial.println("Idle timer started.");
}


// ==================================================
// LOOP
// ==================================================

void loop()
{
    // ==================================================
    // KEYPAD
    // ==================================================

    char key =
        keypad.getKey();


    if (key)
    {
        // ==================================================
        // USER ACTIVITY DETECTED
        // ==================================================

        lastActivityTime = millis();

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

                // User interaction happened
                lastActivityTime = millis();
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


    // ==================================================
    // DEEP SLEEP CHECK
    // ==================================================

    if (
        millis() - lastActivityTime
        >= IDLE_TIME
    )
    {
        Serial.println();
        Serial.print("Idle time: ");
        Serial.print(
            millis() - lastActivityTime
        );
        Serial.println(" ms");

        enterDeepSleep();
    }


    // Small delay to avoid unnecessary CPU usage
    delay(10);
}