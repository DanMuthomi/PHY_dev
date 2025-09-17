/*
  main.c - Minimal LED Blink Example for PHY6222 (TH05F EVB)
*/

#include "bus_dev.h"
#include "gpio.h"
#include "clock.h"
#include "global_config.h"
#include "jump_function.h"
#include "pwrmgr.h"
#include "mcu.h"
#include "log.h"
#include "watchdog.h"

// Add missing global (not defined in SDK)
volatile uint8 g_clk32K_config;
// Provide missing definition for g_system_clk (declared extern in SDK)
sysclk_t g_system_clk = SYS_CLK_DBL_32M;  // default init (safe)

// LED pins on TH05F EVB (RGB LED via jumpers)
#define LED_RED     GPIO_P14
#define LED_GREEN   GPIO_P32
#define LED_BLUE    GPIO_P33
#define LED_extern  GPIO_P14

// LED polarity (common-anode → 0 = ON, 1 = OFF)
#define LED_ON   0
#define LED_OFF  1

// Delay function (blocking)
static void delay_ms(uint32_t ms) {
    for (volatile uint32_t i = 0; i < (ms * 8000); i++); // crude delay
}

// Initialize LEDs as GPIO outputs
static void hal_led_init(void) {
    hal_gpio_pin_init(LED_RED,   GPIO_OUTPUT);
    hal_gpio_pin_init(LED_GREEN, GPIO_OUTPUT);
    hal_gpio_pin_init(LED_BLUE,  GPIO_OUTPUT);

    hal_gpio_write(LED_RED,   0);
    hal_gpio_write(LED_GREEN, 0);
    hal_gpio_write(LED_BLUE,  0);
}

int main(void) {
    // Basic system setup
    g_system_clk = SYS_CLK_XTAL_16M;
    g_clk32K_config = CLK_32K_RCOSC;

    watchdog_config(WDG_32S);   // disable sleep
    drv_irq_init();
    clk_init(g_system_clk);
    hal_pwrmgr_init();
    hal_gpio_init();
    LOG_INIT();

    hal_led_init();
    LOG("Minimal LED Blink Example starting...\n");

    while (1) {
        hal_gpio_write(LED_RED, 1);
        delay_ms(500);
        hal_gpio_write(LED_RED, 0);
        delay_ms(500);

        hal_gpio_write(LED_GREEN, 1);
        delay_ms(500);
        hal_gpio_write(LED_GREEN, 0);

        hal_gpio_write(LED_BLUE, 1);
        delay_ms(500);
        hal_gpio_write(LED_BLUE, 0);

        hal_gpio_write(LED_extern, 1);
        delay_ms(500);
        hal_gpio_write(LED_extern, 0);
    }

    return 0;
}
