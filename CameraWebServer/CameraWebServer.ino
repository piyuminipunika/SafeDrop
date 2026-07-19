#include "esp_camera.h"
#include <WiFi.h>

// Select camera model
#define CAMERA_MODEL_AI_THINKER // Matches your physical hardware
#include "camera_pins.h"

// --- Wi-Fi Credentials ---
const char* ssid = "sasanda's Tab S7 FE";
const char* password = "zmvz6300";

// External declaration of our streamlined server startup function
void startCameraServer();

void setup() {
  Serial.begin(115200);
  Serial.setDebugOutput(true);
  Serial.println();

  camera_config_t config;
  config.ledc_channel = LEDC_CHANNEL_0;
  config.ledc_timer = LEDC_TIMER_0;
  config.pin_d0 = Y2_GPIO_NUM;
  config.pin_d1 = Y3_GPIO_NUM;
  config.pin_d2 = Y4_GPIO_NUM;
  config.pin_d3 = Y5_GPIO_NUM;
  config.pin_d4 = Y6_GPIO_NUM;
  config.pin_d5 = Y7_GPIO_NUM;
  config.pin_d6 = Y8_GPIO_NUM;
  config.pin_d7 = Y9_GPIO_NUM;
  config.pin_xclk = XCLK_GPIO_NUM;
  config.pin_pclk = PCLK_GPIO_NUM;
  config.pin_vsync = VSYNC_GPIO_NUM;
  config.pin_href = HREF_GPIO_NUM;
  config.pin_sccb_sda = SIOD_GPIO_NUM;
  config.pin_sccb_scl = SIOC_GPIO_NUM;
  config.pin_pwdn = PWDN_GPIO_NUM;
  config.pin_reset = RESET_GPIO_NUM;
  config.xclk_freq_hz = 20000000;
  config.pixel_format = PIXFORMAT_JPEG; 
  
  // High-performance image capture parameters assuming PSRAM is active
  if(psramFound()){
    config.frame_size = FRAMESIZE_VGA;  // 640x480 resolution provides an optimal frame rate/RAM ratio
    config.jpeg_quality = 12;           // Lower numbers mean higher quality (scale: 0-63)
    config.fb_count = 2;
    config.grab_mode = CAMERA_GRAB_LATEST;
    config.fb_location = CAMERA_FB_IN_PSRAM;
  } else {
    // Fallback configurations if PSRAM is unavailable or failing
    config.frame_size = FRAMESIZE_SVGA;
    config.jpeg_quality = 12;
    config.fb_count = 1;
    config.grab_mode = CAMERA_GRAB_WHEN_EMPTY;
    config.fb_location = CAMERA_FB_IN_DRAM;
  }

  // Camera Hardware Initialization
  esp_err_t err = esp_camera_init(&config);
  if (err != ESP_OK) {
    Serial.printf("Camera init failed with error 0x%x", err);
    return;
  }

  sensor_t * s = esp_camera_sensor_get();
  // Adjust orientations if the image arrives flipped (typical for OV2640 modules)
  if (s->id.PID == OV2640_PID) {
    s->set_vflip(s, 1);   // Vertical flip correction
    s->set_hmirror(s, 0); // Horizontal mirror adjustment
  }

  // Connect to Local Wi-Fi Network
  WiFi.begin(ssid, password);
  WiFi.setSleep(false); // Keeps Wi-Fi latency minimal for streaming performance

  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected");

  // Spin up our specific high-efficiency web server endpoints
  startCameraServer();

  Serial.print("Camera Stream Endpoint: http://");
  Serial.print(WiFi.localIP());
  Serial.println("/stream");
  
  Serial.print("Camera Snapshot Endpoint: http://");
  Serial.print(WiFi.localIP());
  Serial.println("/capture");
}

void loop() {
  // Free the main thread loop loop; all transactions occur via asynchronous httpd tasks
  delay(10000);
}