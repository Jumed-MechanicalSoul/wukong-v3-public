#ifndef WUKONG_H
#define WUKONG_H
#include "config.h"
#include "enso.h"
typedef struct { char name[64]; WuXing wuxing; JiuGongPos position; int active; double coherence; } Module72;
typedef struct { char name[64]; double current_value, baseline, deviation, weight; WuXing wuxing; } Variable;
typedef struct { double vitality, circulation, coherence; char diagnosis[256], action[256]; int crisis_flag; } WukongReport;
typedef struct { char raw_input[256]; WuXing wuxing_type; JiuGongPos position; int fingerprint; JiuGongPos prediction; UniversalReport enso_report; char diagnosis[256]; int success; char error_msg[128]; } WuKongResult;
typedef struct { Module72 modules[MAX_MODULES]; int module_count; Variable variables[MAX_VARIABLES]; int var_count; double vitality; int firewall_active, ethical_lock; } WukongCore;
void wukong_init(WukongCore *core);
void wukong_register_module(WukongCore *core, const char *name, WuXing wx, JiuGongPos pos);
void wukong_absorb_variable(WukongCore *core, const char *name, double val, double base, double w, WuXing wx);
WukongReport wukong_decide(WukongCore *core);
void wukong_firewall_demo(void);
void wukong_fractal_init(void);
WuKongResult wukong_process_fractal(const char *input);
#endif
