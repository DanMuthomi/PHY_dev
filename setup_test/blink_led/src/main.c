#include "gpio.h"
#include "clock.h"
#include "pwrmgr.h"
#include "types.h"

#define LED_R_PIN   P31
#define LED_G_PIN   P32
#define LED_B_PIN   P33

static void delay_ms(uint32_t ms) {
    volatile uint32_t count;
    while(ms--) {
        count = 8000; // ~1ms at 16MHz (adjust if clock different)
        while(count--);
    }
}

int main(void) {
    // Initialize GPIOs as outputs
    hal_gpio_pin_init(LED_R_PIN, GPIO_OUTPUT);
    hal_gpio_pin_init(LED_G_PIN, GPIO_OUTPUT);
    hal_gpio_pin_init(LED_B_PIN, GPIO_OUTPUT);

    while (1) {
        hal_gpio_write(LED_R_PIN, 1);
        delay_ms(300);
        hal_gpio_write(LED_R_PIN, 0);

        hal_gpio_write(LED_G_PIN, 1);
        delay_ms(300);
        hal_gpio_write(LED_G_PIN, 0);

        hal_gpio_write(LED_B_PIN, 1);
        delay_ms(300);
        hal_gpio_write(LED_B_PIN, 0);
    }
}