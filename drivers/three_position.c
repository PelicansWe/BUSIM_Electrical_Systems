#include "three_position.h"

#define DEBOUNCE_US 20000

static int last_position[NUM_BANK0_GPIOS];
static int last_reading[NUM_BANK0_GPIOS];
static uint64_t start[NUM_BANK0_GPIOS];

void configure_three_position(uint pin) {
  // Configure pin A
  gpio_init(pin);
  gpio_set_dir(pin, GPIO_IN);
  gpio_pull_up(pin);

  // Configure pin B
  gpio_init(pin + 1);
  gpio_set_dir(pin + 1, GPIO_IN);
  gpio_pull_up(pin + 1);

  last_position[pin] = read_three_position(pin);
}

int read_three_position(uint pin) {
  bool a = !gpio_get(pin);     // Find pin A
  bool b = !gpio_get(pin + 1); // Find pin B

  if (a && !b) {
    return THREE_POSITION_A;
  } else if (!a && b) {
    return THREE_POSITION_B;
  } else {
    return THREE_POSITION_MIDDLE;
  }
}

// gets the last position
int get_three_position(uint pin) { return last_position[pin]; }

bool update_three_position(uint pin) {
  int current_position = read_three_position(pin);

  if (current_position != last_reading[pin]) {
    last_reading[pin] = current_position;
    start[pin] = time_us_64();
    return false;
  }

  if (time_us_64() - start[pin] > DEBOUNCE_US &&
      current_position != last_position[pin]) {
    last_position[pin] = current_position;
    return true;
  }
  return false;
}
