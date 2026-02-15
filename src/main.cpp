#include <Arduino.h>
#include <WiFi.h>
#include "driver/rmt.h"
#include <SPIFFS.h>

#include "webserver.h"
#include "kc_encoder.h"

static const char *kApSsid = "KC-Remote-Keyboard";
static const char *kApPass = "kc85remote";

static void handle_keycode(uint8_t code) {
  char bits[128];
  kc_encode_bits(code, bits, sizeof(bits));
  webserver_send_bits(bits);
  sendKCKey(code);
}

static void handle_text(const char *text) {
  while (*text) {
    uint8_t code = 0;
    if (kc_map_ascii((uint8_t)*text, &code)) {
      handle_keycode(code);
    } else {
      Serial.printf("No KC map for ASCII 0x%02X\n", (uint8_t)*text);
    }
    text++;
  }
}

static void handle_test_mode(bool enabled) {
  kc_set_test_mode(enabled);
  Serial.printf("Test mode: %s\n", enabled ? "on" : "off");
}

void setup() {
  Serial.begin(115200);
  delay(200);
  Serial.println("KC Remote Keyboard starting");

  WiFi.mode(WIFI_AP);
  WiFi.softAP(kApSsid, kApPass);

  if (!SPIFFS.begin(true)) {
    Serial.println("SPIFFS mount failed");
  }

  kc_encoder_init(GPIO_NUM_5);

  webserver_begin();
  webserver_set_key_handler(handle_keycode);
  webserver_set_text_handler(handle_text);
  webserver_set_test_handler(handle_test_mode);

  Serial.printf("AP SSID: %s\n", kApSsid);
  Serial.printf("AP IP: %s\n", WiFi.softAPIP().toString().c_str());
}

void loop() {
  webserver_loop();
}
