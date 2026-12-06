#include "three_position.h"

#define THREE_POSITION_A 0
#define THREE_POSITION_MIDDLE 1
#define THREE_POSITION_B 2

static int last_position[NUM_BANK0_GPIOS];

void configure_three_position(uint pin) {
  // Configure pin A
  gpio_init(pin);
  gpio_set_dir(pin, GPIO_IN);
  gpio_pull_down(pin);

  // Configure pin B
  gpio_init(pin + 1);
  gpio_set_dir(pin + 1, GPIO_IN);
  gpio_pull_down(pin + 1);

  last_position[pin] = read_three_position(pin);
}

int read_three_position(uint pin) {
  bool a = gpio_get(pin);     // Find pin A
  bool b = gpio_get(pin + 1); // Find pin B

  if (a && !b) {
    return THREE_POSITION_A;
  } else if (!a && b) {
    return THREE_POSITION_B;
  } else {
    return THREE_POSITION_MIDDLE;
  }
}

bool update_three_position(uint pin) {
  int current_position = read_three_position(pin);

  if (current_position != last_position[pin]) {
    last_position[pin] = current_position;
    return true;
  }
  return false;
}
