#include "core/powerSave.h"
#include "core/utils.h"
#include "hal/bright/bright.h"
#include "hal/device.h"
#include "hal/inputs/touch.h"
#include "interface.h"

#define BTN_ACT LOW

// Definição dos 5 Botões de Navegação
#define BTN_UP    26  // D26
#define BTN_DOWN  25  // D25
#define BTN_LEFT  33  // D33 (Voltar / Esquerda)
#define BTN_RIGHT 27  // D27 (Direita)
#define BTN_SEL   32  // D32 (OK / Confirmar)

void _setup_gpio() {
    bruceConfigPins.rotation = 1;
    bruceConfigPins.irTx = 2;   // D2
    bruceConfigPins.irRx = 35;  // D35

    // PN532 em modo I2C (D21 e D22)
    bruceConfigPins.i2c_bus = {(gpio_num_t)21, (gpio_num_t)22};

    // GPS NEO-6M na UART0
    bruceConfigPins.uart_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.gps_bus = {(gpio_num_t)3, (gpio_num_t)1};
    bruceConfigPins.badusb_bus = {(gpio_num_t)3, (gpio_num_t)1};

    // SPI Genérico / Compartilhado (SCK=18, MISO=19, MOSI=23)
    bruceConfigPins.outer_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};
    bruceConfigPins.PN532_bus = {(gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15};

    // CC1101 (CS=D15, GDO0=D4)
    bruceConfigPins.CC1101_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)15, (gpio_num_t)4
    };

    // nRF24L01 (CSN=D13, CE=D14)
    bruceConfigPins.NRF24_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)13, (gpio_num_t)14
    };

    // Leitor Micro SD (CS=D12)
    bruceConfigPins.SDCARD_bus = {
        (gpio_num_t)18, (gpio_num_t)19, (gpio_num_t)23, (gpio_num_t)12
    };

    // Configuração dos Pinos dos 5 Botões com Pullup Interno
    pinMode(BTN_UP, INPUT_PULLUP);
    pinMode(BTN_DOWN, INPUT_PULLUP);
    pinMode(BTN_LEFT, INPUT_PULLUP);
    pinMode(BTN_RIGHT, INPUT_PULLUP);
    pinMode(BTN_SEL, INPUT_PULLUP);

    bruceConfig.colorInverted = 1;
}

void _post_setup_gpio() {
    // Tela sem controle de brilho via pino (luz de fundo direta no VCC)
    hal_bright_attach(-1);
}

void _setBrightness(uint8_t brightval) {
    // Sem backlight ajustável
}

void InputHandler(void) {
    static long d_tmp = 0;
    if (millis() - d_tmp > 200) {
        if (digitalRead(BTN_UP) == BTN_ACT) {
            PrevPress = true;
            d_tmp = millis();
        }
        else if (digitalRead(BTN_DOWN) == BTN_ACT) {
            NextPress = true;
            d_tmp = millis();
        }
        else if (digitalRead(BTN_LEFT) == BTN_ACT) {
            EscPress = true;
            d_tmp = millis();
        }
        else if (digitalRead(BTN_RIGHT) == BTN_ACT) {
            NextPress = true;
            d_tmp = millis();
        }
        else if (digitalRead(BTN_SEL) == BTN_ACT) {
            SelPress = true;
            d_tmp = millis();
        }
    }
    checkPowerSaveTime();
}

void powerOff() {
    esp_deep_sleep_start();
}

void goToDeepSleep() {
    esp_deep_sleep_start();
}

void checkReboot() {}
