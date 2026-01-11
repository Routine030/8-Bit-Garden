#include "hardware_core.h"
#include "plant_animation.h"
#include <stdio.h>
#include <stdlib.h>

void initialize_plant(ElectronicPlant *plant) {
    plant->water_level = MAX_WATER_NEED;
    plant->age_seconds = 0; //累積總年齡
    plant->remaining_seconds = 0;
    plant->current_stage = STAGE_SEED;
    printf("[INIT] 植物已初始化為 種子期。\n");
}

void update_plant_attributes(ElectronicPlant *plant) {
    if (plant->current_stage == STAGE_DEATH) return;

    plant->age_seconds++;
    plant->remaining_seconds++;

    if (plant->remaining_seconds >= WATER_RATE_SECONDS) {
        plant->water_level--;
        plant->remaining_seconds = 0;
        
        printf("[UPDATE] 水分減少 1 點，目前: %d/%d\n", 
               plant->water_level, MAX_WATER_NEED);
    }

    // 檢查缺水致死
    if (plant->water_level <= 0) {
        plant->water_level = 0;
        plant->current_stage = STAGE_DEATH;
        config_animation(ANIM_DEATH,10);
        printf("[FATAL] 缺乏水分！植物死亡。\n");
    }
}

void check_for_stage_transition(ElectronicPlant *plant) {
    if (plant->current_stage == STAGE_DEATH) return;

    if (plant->current_stage == STAGE_SEED) {
        if (plant->age_seconds >= GROWING_THRESHOLD_SECONDS && plant->water_level > MID_WATER_NEED) {
            plant->current_stage = STAGE_GROWING;
            config_animation(ANIM_LEVELUP,6);
            printf("-------------------------------------------\n");
            printf("[STAGE] 恭喜！植物從 種子期 進入 成長期！\n");
            printf("-------------------------------------------\n");
        } else if (plant->age_seconds >= GROWING_THRESHOLD_SECONDS) {
             printf("[INFO] 已達成長年齡，但水分 <%d，無法成長。\n", plant->water_level);
        }
    } else if(plant->current_stage == STAGE_GROWING){
        if (plant->age_seconds >= (GROWING_THRESHOLD_SECONDS*2) && plant->water_level > MID_WATER_NEED) {
            plant->current_stage = STAGE_MATURE;
            config_animation(ANIM_LEVELUP,6);
            printf("-------------------------------------------\n");
            printf("[STAGE] 恭喜！植物從 成長期 進入 成熟期！\n");
            printf("-------------------------------------------\n");
        }  else if (plant->age_seconds >= GROWING_THRESHOLD_SECONDS*2) {
             printf("[INFO] 已達成長年齡，但水分 <%d，無法成長。\n", plant->water_level);
        }
    }
}
void handle_user_input(ElectronicPlant *plant, UserActionType action) {
    if (plant->current_stage == STAGE_DEATH) {
        printf("Plant is dead!");
        return;
    }
    switch (action) {
        case ACTION_WATER:
            if(plant->water_level<MAX_WATER_NEED){
                plant->water_level++;
                config_animation(ANIM_WATER, 6); //僅設定參數: type, frames
                printf("💧 水分增加: %d/%d\n", plant->water_level, MAX_WATER_NEED);
            }
            break;
        
        // [TODO] 未來可擴充功能
        case ACTION_FERTILIZE:
        case ACTION_DEBUG:
        case ACTION_PET:
        case ACTION_CHECK_FORTUNE:
        case ACTION_EXIT_SLEEP:
            printf("[EXIT] do nothing\n");
            break;
        default:
            printf("ERROR: Unknown action type.\n");
            break;
    }
}