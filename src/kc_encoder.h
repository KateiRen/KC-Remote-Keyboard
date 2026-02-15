#pragma once

#include <stddef.h>
#include <stdint.h>
#include "driver/gpio.h"

void kc_encoder_init(gpio_num_t pin);
void kc_set_test_mode(bool enabled);
bool kc_map_ascii(uint8_t ascii, uint8_t *keycode);
size_t kc_encode_bits(uint8_t keycode, char *out, size_t out_len);
void sendKCKey(uint8_t keycode);
