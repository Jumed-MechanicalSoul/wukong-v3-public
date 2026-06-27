#ifndef MONSTER44_H
#define MONSTER44_H
#include "config.h"
typedef struct { int layer; double angle; double wuxing_energy[5]; int thermo_direction; int entropy_delta; } M44Result;
void m44_init(void);
M44Result m44_digest(int atom, WuXing context);
void m44_contract_force(void);
void m44_reset(void);
int  m44_layer_count(void);
#endif
