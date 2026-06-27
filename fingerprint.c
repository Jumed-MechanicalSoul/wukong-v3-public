#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "fingerprint.h"
#define MAGIC_DISPERSER 142857.0
static int rule_map[5][4] = {{0,6,3,9},{12,18,15,21},{24,30,27,33},{36,42,39,45},{48,54,51,57}};
void fingerprint_init(void) {}
int fingerprint_map(const double wuxing_energy[5], int thermo_direction) {
    WuXing dominant = WU_TU;
    double max_energy = -1.0, second_max = 0.0, min_energy = 1.0, uniformity, disperser, tweak;
    for (int i = 0; i < 5; i++) {
        if (wuxing_energy[i] > max_energy) { max_energy = wuxing_energy[i]; dominant = (WuXing)i; }
        if (wuxing_energy[i] < min_energy) min_energy = wuxing_energy[i];
    }
    uniformity = max_energy - min_energy;
    if (uniformity < 0.05) {
        disperser = 0.0;
        for (int i = 0; i < 5; i++) disperser += wuxing_energy[i] * (MAGIC_DISPERSER * (i + 1));
        dominant = (WuXing)(((int)(disperser * 1000.0)) % 5);
        max_energy = 0.5 + (disperser - floor(disperser)) * 0.5;
    }
    for (int i = 0; i < 5; i++) if (i != (int)dominant && wuxing_energy[i] > second_max) second_max = wuxing_energy[i];
    if (thermo_direction < 0) thermo_direction = 0;
    if (thermo_direction > 3) thermo_direction = 2;
    tweak = (max_energy * MAGIC_DISPERSER) - floor(max_energy * MAGIC_DISPERSER);
    int offset = (int)((second_max + tweak) * 12.0);
    if (offset >= 12) offset = 11;
    int hex_id = rule_map[dominant][thermo_direction] + offset;
    if (hex_id >= 64) hex_id -= 64;
    int pattern = (thermo_direction == 0) ? 0 : (thermo_direction == 1) ? 4 : (thermo_direction == 2) ? 2 : 6;
    return (hex_id * 8 + pattern) % 512;
}
void fingerprint_register_rule(WuXing dominant, int thermo, int hex_base) {
    if (dominant >=0 && dominant<=4 && thermo>=0 && thermo<=3 && hex_base>=0 && hex_base<=63)
        rule_map[dominant][thermo] = hex_base;
}
int fingerprint_hex_id(int fp) { return (fp >= 0 && fp < 512) ? fp / 8 : 0; }
int fingerprint_pattern(int fp) { return (fp >= 0 && fp < 512) ? fp % 8 : 0; }
