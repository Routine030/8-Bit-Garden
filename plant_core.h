#include <time.h>
#include <stdbool.h>

// 每隔多少秒，飢餓度會增加 1 點
#define WATER_RATE_SECONDS 10

// 幼苗期成長到下一階段所需的總年齡 (秒)
#define GROWING_THRESHOLD_SECONDS 30

#define MAX_WATER_NEED 10
#define MID_WATER_NEED 5

typedef enum {
    STAGE_SEED,     // 種子
    STAGE_GROWING,     // 幼苗
    STAGE_MATURE,      // 成熟
    STAGE_DEATH        // 死亡
} Stage;

typedef enum {
    CAUSE_NONE,              // 初始值 (未死亡)
    CAUSE_STARVATION,        // 營養不良
    CAUSE_DEHYDRATION,       // 渴死
    CAUSE_OVERWATERING,      // 淹死
    CAUSE_POISONING,         // 中毒
    CAUSE_OLD_AGE            // 老死
} PlantDeathCause;

typedef struct {
    int water_level;    //水分
    long age_seconds;      // 植物的總年齡 (用於判斷成長階段)
    double remaining_seconds;
    Stage current_stage;  // 當前的生命階段   
    // int fertilizer_level;      //施肥
    // int debug_level;       //除蟲
    // int close_level;       //親密度
    // int happiness_score;   //幸運值
    // time_t death_timestamp;     // 記錄死亡發生的時間點
    // PlantDeathCause cause_of_death; // 記錄死因
} ElectronicPlant;

typedef enum {
    ACTION_NONE,
    ACTION_WATER,
    ACTION_FERTILIZE,      // 施肥
    ACTION_DEBUG,           // 除蟲
    ACTION_PET,            // 撫摸
    ACTION_CHECK_FORTUNE,   // 占卜
    ACTION_MENU_SELECT,    // 選單選擇
    ACTION_EXIT_SLEEP,     // 喚醒植物
    ACTION_COUNT
} UserActionType;

void initialize_plant(ElectronicPlant *plant);
void update_plant_attributes(ElectronicPlant *plant);
void check_for_stage_transition(ElectronicPlant *plant);
void handle_user_input(ElectronicPlant *plant, UserActionType action);