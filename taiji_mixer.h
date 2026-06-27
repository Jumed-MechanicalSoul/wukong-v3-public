#ifndef TAIJI_MIXER_H
#define TAIJI_MIXER_H
#include "config.h"
typedef struct { double vitality, circulation, global_coherence; double hexagram_state[HEX_COUNT]; } GlobalState;
void taiji_mixer_init(void);
GlobalState taiji_mix(const int fingerprints[8], const JiuGongPos predictions[8]);
GlobalState taiji_mix_single(int fingerprint, double deviation);
void taiji_set_weights(double center_weight, double side_weight);
RiemannCurvature taiji_get_curvature(void);
void taiji_repair_curvature(double repair_strength);
#endif
