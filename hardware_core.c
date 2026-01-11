#include <unistd.h>
#include <stdio.h>
#include "plant_led_picture.h"
#include "hardware_core.h"

/**
 * @brief 透過 SPI 發送指令與數據給 MAX7219
 * @param reg_addr 寄存器地址
 * @param data 寫入的數據
 */
void max7219_send(unsigned char reg_addr, unsigned char data)
{
#if 1
    char tx_buf[2]; 
    tx_buf[0] = reg_addr;
    tx_buf[1] = data;
    char rx_buf[2] = {0};

    // 此函式會自動處理 CS 的拉低、傳輸兩個位元組、然後拉高
    bcm2835_spi_transfernb(tx_buf, rx_buf, 2);
#else
    // CS Pin (Pin 24)拉低，開始通訊
    bcm2835_gpio_clr(CS_PIN);
    
    // 發送 16 位元數據 (地址 + 數據)
    bcm2835_spi_transfer(reg_addr);
    bcm2835_spi_transfer(data);
    
    // CS Pin 拉高，鎖存數據並結束通訊
    bcm2835_gpio_set(CS_PIN);
#endif    
}

/**
 * @brief 更新 MAX7219 上的顯示圖案
 * @param pattern 8 byte 陣列圖案
 */
void max7219_update_display(const unsigned char *pattern)
{
    int i;
    for (i = 0; i < 8; i++)
    {
        // 寄存器地址從 1 (Row 0) 到 8 (Row 7)
        max7219_send(i + 1, pattern[i]);
    }
}

/**
 * @brief 初始化 MAX7219
 */
void max7219_init()
{
    // 1. 喚醒晶片 (從關機模式到正常操作)
    max7219_send(MAX7219_REG_SHUTDOWN, 0x01);
    
    // 2. 設置解碼模式為無解碼
    max7219_send(MAX7219_REG_DECODE_MODE, 0x00);
    
    // 3. 設置掃描限制為顯示所有 8 行/數位
    max7219_send(MAX7219_REG_SCAN_LIMIT, 0x07);
    
    // 4. 設置亮度 (0x0F 是最高亮度)
    max7219_send(MAX7219_REG_INTENSITY, 0x04); // 初始設定為中等亮度
    
    // 5. 初始清屏
    for (int i = 1; i <= 8; i++)
    {
        max7219_send(i, 0x00);
    }
}

void bcm2835_spi_init(){
    bcm2835_spi_begin();
    bcm2835_spi_setChipSelectPolarity(CS_PIN, LOW); // 設定 CS 閒置時極性為 HIGH (LOW表示啟用，HIGH表示閒置)
    bcm2835_spi_chipSelect(CS_PIN); // 啟用這個特定的 CS 通道 BCM2835_SPI_CS0

    bcm2835_spi_setBitOrder(BCM2835_SPI_BIT_ORDER_MSBFIRST); 
    bcm2835_spi_setDataMode(BCM2835_SPI_MODE0);
    bcm2835_spi_set_speed_hz(SPI_SPEED_HZ);// 設定時脈速度
}

void bcm2835_gpio_init(){
    // 設置按鈕 GPIO 腳位為輸入模式，並啟用內部上拉電阻
    bcm2835_gpio_fsel(BUTTON_A, BCM2835_GPIO_FSEL_INPT);
    bcm2835_gpio_set_pud(BUTTON_A, BCM2835_GPIO_PUD_UP);

    bcm2835_gpio_fsel(BUTTON_RESET, BCM2835_GPIO_FSEL_INPT);
    bcm2835_gpio_set_pud(BUTTON_RESET, BCM2835_GPIO_PUD_UP);
}

void hw_display_led(int stage, int led_index){
    const Sprite *to_draw = &evolution_path[stage].frames[led_index];
    max7219_update_display(to_draw->data);//[TODO]
}