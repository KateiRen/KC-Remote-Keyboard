#pragma once

#include <stdint.h>

using key_handler_t = void (*)(uint8_t);
using text_handler_t = void (*)(const char *);
using test_handler_t = void (*)(bool);

void webserver_begin();
void webserver_loop();
void webserver_set_key_handler(key_handler_t handler);
void webserver_set_text_handler(text_handler_t handler);
void webserver_set_test_handler(test_handler_t handler);
void webserver_send_bits(const char *bits);
