#ifndef FINGERPRINT_H
#define FINGERPRINT_H
#include "config.h"
void fingerprint_init(void);
int  fingerprint_map(const double wuxing_energy[5], int thermo_direction);
void fingerprint_register_rule(WuXing dominant, int thermo, int hex_base);
int  fingerprint_hex_id(int fp);
int  fingerprint_pattern(int fp);
#endif
