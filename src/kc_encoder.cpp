#include <Arduino.h>
#include "driver/rmt.h"

#include "kc_encoder.h"

static gpio_num_t kc_gpio = GPIO_NUM_NC;
static bool test_mode = false;

// Placeholder timings (TBD). Replace with measured values.
static const uint32_t kStartLowUs = 400;
static const uint32_t kBit0LowUs = 200;
static const uint32_t kBit1LowUs = 400;
static const uint32_t kBitPeriodUs = 800;
static const uint32_t kInterFrameGapUs = 10000;

static uint32_t us_to_ticks(uint32_t us) {
  // With clk_div = 80, 1 tick = 1 us
  return us;
}

void kc_encoder_init(gpio_num_t pin) {
  kc_gpio = pin;

  rmt_config_t config = {};
  config.rmt_mode = RMT_MODE_TX;
  config.channel = RMT_CHANNEL_0;
  config.gpio_num = kc_gpio;
  config.mem_block_num = 1;
  config.clk_div = 80;
  config.tx_config.loop_en = false;
  config.tx_config.carrier_en = false;
  config.tx_config.idle_output_en = true;
  config.tx_config.idle_level = RMT_IDLE_LEVEL_HIGH;
  config.tx_config.carrier_level = RMT_CARRIER_LEVEL_HIGH;
  config.tx_config.carrier_duty_percent = 50;

  rmt_config(&config);
  rmt_driver_install(config.channel, 0, 0);
}

void kc_set_test_mode(bool enabled) {
  test_mode = enabled;
}

bool kc_map_ascii(uint8_t ascii, uint8_t *keycode) {
  if (!keycode) {
    return false;
  }

  // Placeholder: passthrough ASCII for test mode only.
  // Replace with a real KC keycode map after measurement.
  *keycode = ascii;
  return true;
}

size_t kc_encode_bits(uint8_t keycode, char *out, size_t out_len) {
  if (!out || out_len < 3) {
    return 0;
  }

  size_t idx = 0;
  auto append_char = [&](char c) {
    if (idx + 1 < out_len) {
      out[idx++] = c;
      out[idx] = 0;
    }
  };

  append_char('S');
  append_char(' ');

  for (int i = 0; i < 8; ++i) {
    uint8_t bit = (keycode >> i) & 0x01;
    append_char(bit ? '1' : '0');
    append_char(' ');
  }

  return idx;
}

static void fill_item(rmt_item32_t *item, uint32_t low_us, uint32_t period_us) {
  uint32_t low_ticks = us_to_ticks(low_us);
  uint32_t high_ticks = us_to_ticks(period_us - low_us);

  item->level0 = 0;
  item->duration0 = low_ticks;
  item->level1 = 1;
  item->duration1 = high_ticks;
}

void sendKCKey(uint8_t keycode) {
  rmt_item32_t items[16] = {};
  size_t idx = 0;

  // Start bit
  fill_item(&items[idx++], kStartLowUs, kBitPeriodUs);

  // Data bits (LSB-first)
  for (int i = 0; i < 8; ++i) {
    uint8_t bit = (keycode >> i) & 0x01;
    uint32_t low_us = bit ? kBit1LowUs : kBit0LowUs;
    fill_item(&items[idx++], low_us, kBitPeriodUs);
  }

  if (test_mode) {
    Serial.printf("KC send (test): 0x%02X\n", keycode);
    delayMicroseconds(kInterFrameGapUs);
    return;
  }

  rmt_write_items(RMT_CHANNEL_0, items, idx, true);
  delayMicroseconds(kInterFrameGapUs);
}
