#include <Arduino.h>
#include <WiFi.h>
#include <AsyncTCP.h>
#include <ESPAsyncWebServer.h>
#include <SPIFFS.h>

#include "webserver.h"

static AsyncWebServer server(80);
static AsyncWebSocket ws("/ws");

static key_handler_t key_handler = nullptr;
static text_handler_t text_handler = nullptr;
static test_handler_t test_handler = nullptr;

static void on_ws_event(AsyncWebSocket *server_ref, AsyncWebSocketClient *client,
                        AwsEventType type, void *arg, uint8_t *data, size_t len) {
  if (type != WS_EVT_DATA) {
    return;
  }

  AwsFrameInfo *info = (AwsFrameInfo *)arg;
  if (!info->final || info->index != 0 || info->len != len || info->opcode != WS_TEXT) {
    return;
  }

  String msg;
  msg.reserve(len + 1);
  for (size_t i = 0; i < len; ++i) {
    msg += (char)data[i];
  }

  if (msg.startsWith("key:") && key_handler) {
    uint8_t code = (uint8_t)strtoul(msg.c_str() + 4, nullptr, 0);
    key_handler(code);
    return;
  }

  if (msg.startsWith("text:") && text_handler) {
    text_handler(msg.c_str() + 5);
    return;
  }

  if (msg.startsWith("test:") && test_handler) {
    bool enabled = (msg.length() > 5 && msg[5] == '1');
    test_handler(enabled);
    return;
  }
}

void webserver_begin() {
  ws.onEvent(on_ws_event);
  server.addHandler(&ws);
  server.serveStatic("/", SPIFFS, "/").setDefaultFile("index.html");
  server.begin();
}

void webserver_loop() {
  ws.cleanupClients();
}

void webserver_set_key_handler(key_handler_t handler) {
  key_handler = handler;
}

void webserver_set_text_handler(text_handler_t handler) {
  text_handler = handler;
}

void webserver_set_test_handler(test_handler_t handler) {
  test_handler = handler;
}

void webserver_send_bits(const char *bits) {
  if (!bits) {
    return;
  }
  String payload = "bits:";
  payload += bits;
  ws.textAll(payload);
}
