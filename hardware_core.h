#include <bcm2835.h>
// --- 定義腳位 ---
#define CS_PIN   RPI_V2_GPIO_P1_24 // Pin 24, GPIO 8 (CE0) for Chip Select
#define BUTTON_A RPI_V2_GPIO_P1_37 // Pin 37, GPIO 26 (Growth/UP) 按鈕用下拉
#define BUTTON_RESET RPI_V2_GPIO_P1_33 // Pin 33, GPIO 13 (Shrink/DOWN) 按鈕用下拉

#define SPI_SPEED_HZ 1000000

// --- MAX7219 可設定的記憶體位置---
#define MAX7219_REG_DECODE_MODE   0x09 //編碼模式
#define MAX7219_REG_INTENSITY     0x0A //亮度
#define MAX7219_REG_SCAN_LIMIT    0x0B //暫存器個數
#define MAX7219_REG_SHUTDOWN      0x0C
#define MAX7219_REG_DISPLAY_TEST  0x0F

void max7219_send(unsigned char reg_addr, unsigned char data);
void max7219_update_display(const unsigned char *pattern);
void max7219_init();
void bcm2835_spi_init();
void bcm2835_gpio_init();
void hw_display_led();
