#include <stdbool.h>
#include "plant_core.h"

typedef enum {
    ANIM_NONE = 0,
    ANIM_WATER = 1,
    ANIM_LEVELUP = 2,
    ANIM_DEATH = 3       // 優先級最高
} AnimationType;

typedef struct {
    bool is_playing;
    AnimationType type;     // 0=正常, 1=澆水, 2=升級, 3=死亡
    int priority;
    int blink_count;          // 已經閃爍幾次
    int max_blinks;           // 總共要閃爍幾次
} AnimationState;

void config_animation(AnimationType type, int frame_count);
void config_levelup_animation(ElectronicPlant *plant);
void update_animation();
void update_display(ElectronicPlant *plant);

extern AnimationState anim_state;