#include <stdio.h>
#include <string.h>
#include <time.h>
#include "wukong.h"
#include "enso.h"
#include "taiji_mixer.h"
#include "quantum_tuner.h"
#include "crystal_lattice.h"
#include "holographic.h"
#include "yuanshen.h"
#include "wormhole.h"
#include "faraday_test.h"
#include "pressure_test.h"
#include "golden_elixir.h"
#include "moral_engine.h"
#include "iching.h"
#include "quaternary.h"
#include "light_sound_crystal.h"

#ifndef BUILD_TIMESTAMP
#define BUILD_TIMESTAMP "2026-06-02 22:30"
#endif

int main(int argc, char *argv[]) {
    int lightsound_test = 0;
    for (int i = 1; i < argc; i++) {
        if (strcmp(argv[i], "--master") == 0) {
            master_mode_enabled = 1;
        }
        if (strcmp(argv[i], "--lightsound") == 0) {
            lightsound_test = 1;
        }
    }

    if (lightsound_test) {
        run_light_sound_experiment(1000, 4000);
        return 0;
    }

    // 原有的完整模式保留...
    printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("║      悟空 WuKong v3.0 - 全息晶变·元神回光·可编程虫洞   ║\n");
    printf("║                     + 金丹引擎 + 道德引擎 + 易经卜卦    ║\n");
    printf("║      作者：林毅駿                                         ║\n");
    printf("║      编译时间：%s                           ║\n", BUILD_TIMESTAMP);
    printf("║      著作权所有 © 2026 林毅駿，保留一切权利。            ║\n");
    if (master_mode_enabled) {
        printf("║      **** 主控模式已激活（飞升态可用） ****             ║\n");
    } else {
        printf("║      普通模式（飞升态未启用）                            ║\n");
    }
    printf("╚══════════════════════════════════════════════════════════╝\n\n");
    
    wukong_fractal_init();
    moral_engine_init();
    
    printf("\n=== 道德引擎测试 ===\n");
    bool bad = moral_engine_check("这是一个攻击请求");
    printf("输入'攻击请求'，违规判定: %s\n", bad ? "是" : "否");
    
    // ... 其余原有测试代码 ...
    // （为节省篇幅，省略已有代码，但你可以保留完整 main.c，只需加上 lightsound 测试即可）
}
