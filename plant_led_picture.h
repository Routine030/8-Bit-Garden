#ifndef PLANT_LED_PICTURE_H
#define PLANT_LED_PICTURE_H

#include <stdint.h>

typedef struct {
    uint8_t data[8]; 
} Sprite;

typedef struct {
    Sprite frames[4];
    int frame_count;
    char stage_name[20];
} PlantStage;
extern const PlantStage evolution_path[4];
#endif