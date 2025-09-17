/*
  config.h - Basic configuration for LED blink test
*/

#ifndef CONFIG_H
#define CONFIG_H

// Device type
#ifndef DEVICE
#define DEVICE DEVICE_TH05F
#endif

// Device definitions (from original code)
#define DEVICE_THB2     2
#define DEVICE_BTH01    3
#define DEVICE_TH05     5
#define DEVICE_THB1     6
#define DEVICE_THB3     7
#define DEVICE_TH05D    8
#define DEVICE_TH05F    9

// BLE connection parameter defaults
#define DEFAULT_DESIRED_MIN_CONN_INTERVAL   20
#define DEFAULT_DESIRED_MAX_CONN_INTERVAL   40
#define DEFAULT_DESIRED_SLAVE_LATENCY       0
#define DEFAULT_DESIRED_CONN_TIMEOUT        400

// LED configuration
#ifdef GPIO_LED
#define LED_ON  1
#define LED_OFF 0
#endif

// System configuration
#define CFG_SLEEP_MODE PWR_MODE_NO_SLEEP  // Disable sleep for testing

// Simple implementations for missing functions
static inline void init_config(void) {
    // Empty for now - add your configuration here
}

//static inline void drv_irq_init(void) {
    // Basic IRQ initialization
//}

#endif // CONFIG_H