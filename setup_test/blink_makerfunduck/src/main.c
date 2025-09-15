/*
  main.c - LED Blink Example for PHY6222
*/

#include "bus_dev.h"
#include "config.h"
#include "gpio.h"
#include "clock.h"
#include "global_config.h"
#include "timer.h"
#include "jump_function.h"
#include "pwrmgr.h"
#include "mcu.h"
#include "gpio.h"
#include "log.h"
#include "rf_phy_driver.h"
#include "flash.h"
#include "version.h"
#include "watchdog.h"

#define DEFAULT_UART_BAUD	115200

// LED GPIO definitions for TH05F
#define LED_PIN_1   GPIO_P31  // LCD I2C SCL (can be used as GPIO)
#define LED_PIN_2   GPIO_P32  // Available
#define LED_PIN_3   GPIO_P33  // CHT8305 SDA (can be used as GPIO if sensor not used)

/*********************************************************************
 EXTERNAL FUNCTIONS
 */

extern void app_main(void);

/*********************************************************************
 GLOBAL VARIABLES
 */
volatile uint8 g_clk32K_config;
volatile sysclk_t g_spif_clk_config;

// Basic GPIO initialization for LEDs
static void hal_led_init(void) {
    // Initialize LED pins as outputs
    hal_gpio_pin_init(LED_PIN_1, GPIO_OUTPUT);
    hal_gpio_pin_init(LED_PIN_2, GPIO_OUTPUT);
    hal_gpio_pin_init(LED_PIN_3, GPIO_OUTPUT);
    
    // Turn off all LEDs initially
    hal_gpio_write(LED_PIN_1, 0);
    hal_gpio_write(LED_PIN_2, 0);
    hal_gpio_write(LED_PIN_3, 0);
}

static void hal_low_power_io_init(void) {
    // Simplified GPIO init - only configure essential pins
    const ioinit_cfg_t ioInit[] = {
        { GPIO_P00, GPIO_PULL_UP_S }, // GPIO_SPWR Sensor Vdd
        { GPIO_P01, GPIO_PULL_DOWN },
        { GPIO_P02, GPIO_FLOATING }, // GPIO_LPWR LCD driver power
        { GPIO_P03, GPIO_PULL_DOWN },
        { GPIO_P07, GPIO_PULL_DOWN },
        { GPIO_P09, GPIO_PULL_UP }, // TX
        { GPIO_P10, GPIO_PULL_UP }, // RX
        { GPIO_P11, GPIO_PULL_UP }, // ADC
        { GPIO_P14, GPIO_PULL_UP }, // KEY
        { GPIO_P15, GPIO_PULL_UP }, // LED
        { GPIO_P16, GPIO_PULL_DOWN },
        { GPIO_P17, GPIO_PULL_DOWN },
        { GPIO_P18, GPIO_PULL_UP }, // RX2
        { GPIO_P20, GPIO_PULL_UP }, // TX2
        { GPIO_P23, GPIO_PULL_DOWN },
        { GPIO_P24, GPIO_PULL_DOWN },
        { GPIO_P25, GPIO_PULL_DOWN },
        { GPIO_P26, GPIO_FLOATING }, // LCD I2C SDA
        { GPIO_P31, GPIO_FLOATING }, // LED pin - configure as floating for output
        { GPIO_P32, GPIO_FLOATING }, // LED pin - configure as floating for output
        { GPIO_P33, GPIO_FLOATING }, // LED pin - configure as floating for output
        { GPIO_P34, GPIO_FLOATING }  // CHT8305 SCL
    };

    for (uint8_t i = 0; i < sizeof(ioInit) / sizeof(ioinit_cfg_t); i++) {
        hal_gpio_pull_set(ioInit[i].pin, ioInit[i].type);
    }

    // Power management settings
    DCDC_CONFIG_SETTING(0x0a);
    DCDC_REF_CLK_SETTING(1);
    DIG_LDO_CURRENT_SETTING(1);
    
    // RAM retention for power saving
    hal_pwrmgr_RAM_retention(RET_SRAM0);
    hal_pwrmgr_RAM_retention_set();
    subWriteReg(0x4000f014,26,26, 1); // Low current LDO enable
}

static void hal_rfphy_init(void) {
    // Basic RF PHY initialization
    g_rfPhyTxPower = RF_PHY_TX_POWER_0DBM;
    g_rfPhyPktFmt = PKT_FMT_BLE1M;
    g_rfPhyFreqOffSet = RF_PHY_FREQ_FOFF_00KHZ;
    
    // Crystal settings
    XTAL16M_CAP_SETTING(0x09);
    XTAL16M_CURRENT_SETTING(0x01);

    hal_rc32k_clk_tracking_init();
    
    // Boot initialization
    extern void efuse_init(void);
    efuse_init();
    typedef void (*my_function)(void);
    my_function pFunc = (my_function)(0xa2e1);
    pFunc();
}

static void hal_init(void) {
    hal_low_power_io_init();
    clk_init(g_system_clk);
    hal_rtc_clock_config((CLK32K_e) g_clk32K_config);
    hal_pwrmgr_init();
    hal_spif_cache_init(SYS_CLK_DLL_64M, XFRD_FCMD_READ_DUAL);
    hal_gpio_init();
    LOG_INIT();
    hal_led_init(); // Initialize our LED pins
}

/////////////////////////////////////////////////////////////////////////////////////////////////////////
int main(void) {
    g_system_clk = SYS_CLK_XTAL_16M;
    g_clk32K_config = CLK_32K_RCOSC;

    // Disable sleep mode for testing
    watchdog_config(WDG_32S);

    drv_irq_init();
    
    hal_rfphy_init();
    hal_init();

    LOG("LED Blink Test Starting...\n");
    LOG("SDK Version ID %08x\n", SDK_VER_RELEASE_ID);
    
    app_main(); // No return from here

    return 0;
}