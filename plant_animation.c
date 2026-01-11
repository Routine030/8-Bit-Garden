#include "plant_animation.h"
#include "hardware_core.h"
#include "plant_led_picture.h"
#include <stdio.h>
#include <stdlib.h>

// 動畫設定, priority檢查
void config_animation(AnimationType type, int frame_count) {
    int new_priority = type;
    if(anim_state.is_playing && anim_state.priority > new_priority){
        return ;
    }
    anim_state.is_playing = true;
    anim_state.type = type;
    anim_state.blink_count = 0;
    anim_state.max_blinks = frame_count;
}

// 動畫frame count
void update_animation() {
    if (!anim_state.is_playing) return;

    anim_state.blink_count++;

    if (anim_state.blink_count >= anim_state.max_blinks) {
        anim_state.is_playing = false;
        anim_state.blink_count = 0;
        printf("✅ 動畫結束\n");
    }
}

// 將動畫資料送到底層display
void update_display(ElectronicPlant *plant) {
    int stage = plant->current_stage;
    int frame_to_show = 0;

    if (anim_state.is_playing){
        if(anim_state.type == ANIM_WATER) {
            if (anim_state.blink_count % 2 == 0) {
                frame_to_show = 0;  // 正常圖
            } else {
                frame_to_show = 1;  // 澆水圖
            }
        } else if(anim_state.type == ANIM_LEVELUP){ //level up
                stage = 3;
                frame_to_show = 0; 

        } else if(anim_state.type == ANIM_DEATH){ //dead
                stage = 3;
                frame_to_show = 1;
        }
        else{
            frame_to_show = 0;
        }
    }

    // 確保 frame 不超過可用範圍
    const PlantStage *stage_data = &evolution_path[stage];
    if (frame_to_show >= stage_data->frame_count) {
        frame_to_show = 0;
    }

    hw_display_led(stage, frame_to_show);
}