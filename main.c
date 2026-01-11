#include "hardware_core.h"
#include "plant_led_picture.h"
#include "plant_animation.h"
#include <stdio.h>
#include <unistd.h>
#include <time.h>
#include <bcm2835.h>

// ==========================================
// 時間管理 [TODO]拆成檔案
// ==========================================
typedef struct {
    unsigned long last_time_ms;
    unsigned long interval_ms;
} Timer;

// 取得當前時間（毫秒）
unsigned long millis() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (ts.tv_sec * 1000) + (ts.tv_nsec / 1000000);
}

// 檢查計時器是否到期
bool timer_check(Timer *timer) {
    unsigned long current = millis();
    if (current - timer->last_time_ms >= timer->interval_ms) {
        timer->last_time_ms = current;
        return true;
    }
    return false;
}
// ==========================================
// 按鈕處理
// ==========================================
// 按鈕去抖
typedef struct {
    int last_state;
    unsigned long last_change_time;
    bool is_pressed;
} ButtonDebounce;

ButtonDebounce button_a = {HIGH, 0, false};
ButtonDebounce button_reset = {HIGH, 0, false};

#define DEBOUNCE_DELAY_MS 50

bool check_button_press(int pin, ButtonDebounce *btn) {
    int current_state = bcm2835_gpio_lev(pin);
    unsigned long current_time = millis();
    
    if (current_state != btn->last_state) {
        btn->last_change_time = current_time;
    }
    
    if ((current_time - btn->last_change_time) > DEBOUNCE_DELAY_MS) {
        if (current_state == LOW && !btn->is_pressed) {
            btn->is_pressed = true;
            btn->last_state = current_state;
            return true;  //確定按下
        }
        if (current_state == HIGH) {
            btn->is_pressed = false;
        }
    }
    
    btn->last_state = current_state;
    return false;
}
void handle_buttons(ElectronicPlant *plant, bool *should_reset) {
    if (check_button_press(BUTTON_A, &button_a)) {
        printf("🌊 澆水按鈕按下！\n");
        if (plant->water_level < MAX_WATER_NEED && 
            plant->current_stage != STAGE_DEATH) {
            handle_user_input(plant, ACTION_WATER);
        } else if (plant->current_stage == STAGE_DEATH) {
            printf("⚠️ 植物已死亡，無法澆水\n");
        }
    }

    if (check_button_press(BUTTON_RESET, &button_reset)) {
        printf("🔄 重置按鈕按下！\n");
        *should_reset = true;
    }
}

AnimationState anim_state = {false, ANIM_NONE, 0, 0, 0}; //開一個global紀錄要放的動畫

int main() {
    ElectronicPlant my_plant;
    bool should_reset = false;
    time_t last_status_print = time(NULL);
    const char* stage_names[] = {"🌱 種子", "🌿 幼苗", "🌳 成熟", "💀 死亡"};
    char *args[] = {"/proc/self/exe", NULL};

    /* --- 硬體init --- */
    if (!bcm2835_init()){
        printf("bcm2835_init failed. Are you running as root?\n");
        return 0;
    }

    bcm2835_spi_init();
    max7219_init();
    bcm2835_gpio_init();

    /* --- 初始化植物設定 --- */
    initialize_plant(&my_plant);

    /* --- 初始化timer --- */
    Timer button_timer = {millis(), 20};       // 按鈕檢查
    Timer game_logic_timer = {millis(), 1000}; // 遊戲邏輯更新
    Timer animation_timer = {millis(), 200};   // 動畫更新
    Timer display_timer = {millis(), 50};      // 畫面更新
    
    printf("🌱 電子植物系統啟動！\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
    printf("按鈕 A (Pin 37): 澆水\n");
    printf("按鈕 RESET (Pin 33): 重置遊戲\n");
    printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n\n");

    while (my_plant.current_stage != STAGE_DEATH && !should_reset) {
        time_t current_time = time(NULL);    

        // 1. 按鈕處理 20ms
        if (timer_check(&button_timer)) {
            handle_buttons(&my_plant, &should_reset);
        }

        // 2. 遊戲邏輯更新 1000ms - 水分衰減、成長檢查
        if (timer_check(&game_logic_timer)) {
            update_plant_attributes(&my_plant);
            check_for_stage_transition(&my_plant);
            
            //每 5 秒輸出一次狀態
            if (difftime(current_time, last_status_print) >= 5.0) {
                printf("\n📊 [狀態] 階段: %d, 年齡: %ld秒, 水分: %d/%d\n", 
                       my_plant.current_stage, 
                       my_plant.age_seconds, 
                       my_plant.water_level,
                       MAX_WATER_NEED);
                
                // 顯示階段名稱
                printf("   當前階段: %s\n", stage_names[my_plant.current_stage]);
                last_status_print = current_time;
            }
        }

        // 3. 動畫更新 200ms
        if (timer_check(&animation_timer)) {
            update_animation();
        }

        // 4. 畫面更新 50ms
        if (timer_check(&display_timer)) {
            update_display(&my_plant);
        }

        usleep(1000);  // 1ms
    }

    // 處理結束狀態
    if (my_plant.current_stage == STAGE_DEATH) {
        printf("\n💀━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");
        printf("   植物已死亡... 😢\n");
        printf("   存活時間: %ld 秒\n", my_plant.age_seconds);
        printf("   請按 RESET 鈕重新開始\n");
        printf("━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━\n");

        hw_display_led(STAGE_DEATH, 1);

        while (!should_reset) {
            if (check_button_press(BUTTON_RESET, &button_reset)) {
                should_reset = true;
            }
            usleep(10000);
        }
    }

    if (should_reset) {
        printf("\n🔄 系統重置中...\n");
        sleep(1);

        bcm2835_spi_end();
        bcm2835_close();
        
        printf("重新啟動程式...\n\n");
        execv(args[0], args);
    }

    bcm2835_spi_end();
    bcm2835_close();
    return 0;
}