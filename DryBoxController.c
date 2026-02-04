#include <stdio.h>
#include "pico/stdlib.h"
#include "pico/status_led.h"
#include "hardware/spi.h"
#include "hardware/i2c.h"
#include "hardware/dma.h"
#include "hardware/pio.h"
#include "hardware/interp.h"
#include "hardware/timer.h"
#include "hardware/watchdog.h"
#include "hardware/clocks.h"
#include "hardware/uart.h"
#include "hardware/gpio.h"

#include "ssd1306.h"

#include "fonts/font8x8.h"
// SPI Defines
// We are going to use SPI 0, and allocate it to the following GPIO pins
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments
// #define SPI_PORT spi1
// #define PIN_MISO 8
// #define PIN_CS   9
// #define PIN_SCK  10
// #define PIN_MOSI 11

// I2C defines
// This example will use I2C0 on GPIO8 (SDA) and GPIO9 (SCL) running at 400KHz.
// Pins can be changed, see the GPIO function select table in the datasheet for information on GPIO assignments

#define HX711_CLK_PIN   1
#define LC0_DOUT_PIN    0
// #define LC1_DOUT_PIN    2
// #define LC2_DOUT_PIN    3
// #define LC3_DOUT_PIN    4
// #define LC4_DOUT_PIN    5
// #define LC5_DOUT_PIN    6

#define I2C_PORT        i2c0
#define OLED_SDA_PIN    4
#define OLED_SCL_PIN    5

#define STATUS_LED_PIN  16
#define LED_DELAY_MS    250

static ssd1306_t display;

void demo_write();
void pico_led_init(void) {
    #ifdef PICO_DEFAULT_LED_PIN
        gpio_init(PICO_DEFAULT_LED_PIN);
        gpio_set_dir(PICO_DEFAULT_LED_PIN, GPIO_OUT);
    #endif
}
void pico_set_led(bool led_on);
void pico_set_status_led(uint32_t *count);

void display_init(uint8_t pin_sda, uint8_t pin_scl);

void demo_lines() {
  ssd1306_clear(&display);
  // 1. A box around the edges drawn in order from top-left corner clockwise
  uint16_t tl[2] = {0, 0};
  uint16_t tr[2] = {display.width - 1, 0};
  uint16_t bl[2] = {0, display.height - 1};
  uint16_t br[2] = {display.width - 1, display.height - 1};
  ssd1306_draw_line(&display, tl[0], tl[1], tr[0], tr[1]);
  ssd1306_draw_line(&display, tr[0], tr[1], br[0], br[1]);
  ssd1306_draw_line(&display, br[0], br[1], bl[0], bl[1]);
  ssd1306_draw_line(&display, bl[0], bl[1], tl[0], tl[1]);

  // 2. Diagonals from corner to corner
  ssd1306_draw_line(&display, 0, 0, display.width - 1, display.height - 1);
  ssd1306_draw_line(&display, 0, display.height - 1, display.width - 1, 0);
  ssd1306_show(&display);
}

// int main() {
//     bool rc = status_led_init();
//     hard_assert(rc);
//     hard_assert(colored_status_led_supported()); // This assert fails if your board does not have WS2812 support
//     uint32_t count = 0;
//     while (true) {
//         // flash red then green then blue
//         uint32_t color = PICO_COLORED_STATUS_LED_COLOR_FROM_RGB(count % 3 == 0 ? 0xaa : 0, count % 3 == 1 ? 0xaa : 0, count % 3 == 2 ? 0xaa : 0);
//         colored_status_led_set_on_with_color(color);
//         count++;
//         sleep_ms(LED_DELAY_MS);
//         assert(colored_status_led_get_state());
//         colored_status_led_set_state(false);
//         sleep_ms(LED_DELAY_MS);
//         assert(!colored_status_led_get_state());
//     }
//     status_led_deinit();
// }

int main()
{
    stdio_init_all();
    bool rc = status_led_init();
    hard_assert(rc);
    display_init(OLED_SDA_PIN, OLED_SCL_PIN);
    // basic display loop
    uint32_t count = 0;
    printf("Hello!\n");
    while (count < UINT32_MAX) {
        pico_set_status_led(&count);
        printf("hello, the count is: %d\n", count);
        sleep_ms(LED_DELAY_MS);
        demo_write();
    }
    // while (count < UINT32_MAX) {
    //   pico_set_status_led(count);
    // printf("Hello, world! Count is :%d\n",count);
    // }
}

void demo_write() {
    ssd1306_clear(&display);
    ssd1306_draw_str(&display, 10, 10, "Hello!", &font8x8_font);
    ssd1306_show(&display);
}

void display_init(uint8_t pin_sda, uint8_t pin_scl) {
    i2c_init(I2C_PORT, 400 * 1000);
    gpio_set_function(pin_sda, GPIO_FUNC_I2C);
    gpio_set_function(pin_scl, GPIO_FUNC_I2C);
    gpio_pull_up(pin_sda);
    gpio_pull_up(pin_scl);
    ssd1306_init(&display, 128, 32, 0x3C, I2C_PORT, 0); // Initialize 128x64 OLED Display with I2C addr 0x3C
}

void pico_set_led(bool led_on) {
    #ifdef PICO_DEFAULT_LED_PIN
        gpio_put(PICO_DEFAULT_LED_PIN, led_on);
    #endif
}
void pico_set_status_led(uint32_t *count) {
    uint32_t color = PICO_COLORED_STATUS_LED_COLOR_FROM_RGB(*count % 3 == 0 ? 0xaa : 0, *count % 3 == 1 ? 0xaa : 0, *count % 3 == 2 ? 0xaa : 0);
    colored_status_led_set_on_with_color(color);
    uint32_t tmp = *count;
    tmp++;
    *count = tmp;
    sleep_ms(LED_DELAY_MS);
    assert(colored_status_led_get_state());
    colored_status_led_set_state(false);
}
    