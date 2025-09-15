/*
  app_main.c - LED Blink Application Logic
*/

#include "gpio.h"
#include "log.h"
#include "timer.h"
#include "pwrmgr.h"

// LED GPIO definitions
#define LED_PIN_1   GPIO_P31  
#define LED_PIN_2   GPIO_P32  
#define LED_PIN_3   GPIO_P33  

// LED states
static uint8_t led1_state = 0;
static uint8_t led2_state = 0;
static uint8_t led3_state = 0;
static uint8_t led_pattern = 0;

// Timer callback for LED blinking
static void led_blink_timer_callback(uint8_t evt) {
    static uint32_t counter = 0;
    
    counter++;
    
    // Pattern 1: Simple blink all LEDs together (every 500ms)
    if (led_pattern == 0) {
        if (counter % 50 == 0) { // 500ms intervals (assuming 10ms timer)
            led1_state = !led1_state;
            led2_state = led1_state;
            led3_state = led1_state;
            
            hal_gpio_write(LED_PIN_1, led1_state);
            hal_gpio_write(LED_PIN_2, led2_state);
            hal_gpio_write(LED_PIN_3, led3_state);
            
            LOG("LEDs: %s\n", led1_state ? "ON" : "OFF");
        }
    }
    // Pattern 2: Sequential blinking (every 200ms)
    else if (led_pattern == 1) {
        if (counter % 20 == 0) { // 200ms intervals
            // Turn off all LEDs first
            hal_gpio_write(LED_PIN_1, 0);
            hal_gpio_write(LED_PIN_2, 0);
            hal_gpio_write(LED_PIN_3, 0);
            
            // Turn on one LED based on sequence
            uint8_t seq = (counter / 20) % 3;
            switch(seq) {
                case 0:
                    hal_gpio_write(LED_PIN_1, 1);
                    LOG("LED1 ON\n");
                    break;
                case 1:
                    hal_gpio_write(LED_PIN_2, 1);
                    LOG("LED2 ON\n");
                    break;
                case 2:
                    hal_gpio_write(LED_PIN_3, 1);
                    LOG("LED3 ON\n");
                    break;
            }
        }
    }
    // Pattern 3: Fast blink (every 100ms)
    else if (led_pattern == 2) {
        if (counter % 10 == 0) { // 100ms intervals
            led1_state = !led1_state;
            hal_gpio_write(LED_PIN_1, led1_state);
            hal_gpio_write(LED_PIN_2, !led1_state);
            hal_gpio_write(LED_PIN_3, led1_state);
            
            LOG("Fast blink: %s\n", led1_state ? "ON" : "OFF");
        }
    }
    
    // Change pattern every 10 seconds
    if (counter % 1000 == 0) { // 10 seconds
        led_pattern = (led_pattern + 1) % 3;
        LOG("Switching to pattern %d\n", led_pattern);
    }
}

// Initialize timer for LED blinking
static void setup_blink_timer(void) {
    hal_timer_init(led_blink_timer_callback);
    hal_timer_set(AP_TIMER_ID_6, 10000); // 10ms timer (10000 us)
    //hal_timer_start(AP_TIMER_ID_6);
}

// Simple test to turn on LEDs immediately
void test_leds_on(void) {
    LOG("Testing LEDs - turning all ON\n");
    hal_gpio_write(LED_PIN_1, 1);
    hal_gpio_write(LED_PIN_2, 1); 
    hal_gpio_write(LED_PIN_3, 1);
    
    // Keep them on for 2 seconds
    for(volatile uint32_t i = 0; i < 1000000; i++); 
    
    LOG("Testing LEDs - turning all OFF\n");
    hal_gpio_write(LED_PIN_1, 0);
    hal_gpio_write(LED_PIN_2, 0);
    hal_gpio_write(LED_PIN_3, 0);
    
    // Wait 1 second before starting blink pattern
    for(volatile uint32_t i = 0; i < 500000; i++);
}

void app_main(void) {
    LOG("Starting LED Blink Application\n");
    LOG("LED Pins: P31=%d, P32=%d, P33=%d\n", LED_PIN_1, LED_PIN_2, LED_PIN_3);
    
    // Test LEDs first to make sure they work
    test_leds_on();
    
    // Setup timer-based blinking
    setup_blink_timer();
    
    LOG("LED blink timer started\n");
    
    // Main loop - just keep the system alive
    while (1) {
        // Process timer events
        //hal_timer_process_evt();
        
        // Allow system to enter low power mode briefly
        // but wake up for timer events
        //hal_pwrmgr_enter_sleep();
    }
}