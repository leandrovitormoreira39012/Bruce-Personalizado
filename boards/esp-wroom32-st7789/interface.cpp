#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/buttons.h"
#include <interface.h>

#define BTN_ACT LOW
#define SEL_BTN  32
#define UP_BTN   26
#define DW_BTN   25
#define L_BTN    33
#define R_BTN    27
#define ESC_BTN  -1

static DeviceButtons buttonsCfg() {
    return DeviceButtons{L_BTN, R_BTN, UP_BTN, DW_BTN, SEL_BTN, ESC_BTN};
}

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 2;
    bruceConfigPins.i2c_bus = {(gpio_num_t)21, (gpio_num_t)22};
    bruceConfigPins.rfTx = 2;
    bruceConfigPins.rfRx = 35;
    bruceConfigPins.uart_bus   = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus    = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1};

    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};

    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)4
    };

    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)13, (gpio_num_t)14
    };

    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)12
    };

    hal_buttons_init(buttonsCfg(), 5);

    bruceConfig.colorInverted = 1;
}

void _post_setup_gpio() {}

void _setBrightness(uint8_t brightval) {}

void InputHandler(void) {
    hal_buttons_poll_5(buttonsCfg());
}

void powerOff() { esp_deep_sleep_start(); }

void goToDeepSleep() { esp_deep_sleep_start(); }

void checkReboot() {}

void sdrBankHeapInit() {}
void sdrBankReleaseForRadio() {}
