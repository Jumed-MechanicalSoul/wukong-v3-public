#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "monster44.h"
#define HARMONIC_DENOMINATOR 142857.0
static int pi_digits[MONSTER44_PI_DIGITS];
static int pi_index = 0, current_layer = 0;
static void precompute_pi(void) {
    int *coeff = calloc(MONSTER44_PI_DIGITS * 4, sizeof(int));
    if (!coeff) return;
    for (int i = 0; i < MONSTER44_PI_DIGITS * 4; i++) coeff[i] = 2;
    for (int i = 0; i < MONSTER44_PI_DIGITS; i++) {
        int carry = 0;
        for (int j = MONSTER44_PI_DIGITS * 4 - 1; j > 0; j--) {
            int x = coeff[j] * 10 + carry;
            coeff[j] = x % (2 * j + 1);
            carry = x / (2 * j + 1) * j;
        }
        int x = coeff[0] * 10 + carry;
        coeff[0] = x % 10;
        pi_digits[i] = x / 10;
    }
    free(coeff);
}
static void calc_wuxing_energy(int pi_val, WuXing context, double energy[5]) {
    int base = pi_val % 5;
    double raw[5], total = 0.0, harmonic;
    for (int i = 0; i < 5; i++) { raw[i] = ((base + i) % 5 + 1) / 15.0; total += raw[i]; }
    for (int i = 0; i < 5; i++) energy[i] = raw[i] / total;
    energy[context] *= 1.2;
    harmonic = (pi_val * HARMONIC_DENOMINATOR) - floor(pi_val * HARMONIC_DENOMINATOR);
    for (int i = 0; i < 5; i++) energy[i] += harmonic * 0.01 * (i - 2);
    total = 0.0;
    for (int i = 0; i < 5; i++) { if (energy[i] < 0.0) energy[i] = 0.0; total += energy[i]; }
    for (int i = 0; i < 5; i++) energy[i] /= total;
}
static int calc_thermo(int prev_pi, int curr_pi) {
    if (curr_pi == 4) return 3;
    if (curr_pi > prev_pi) return 0;
    if (curr_pi < prev_pi) return 1;
    return 2;
}
void m44_init(void) { precompute_pi(); pi_index = 0; current_layer = 0; }
M44Result m44_digest(int atom, WuXing context) {
    M44Result result = {0};
    int pi_val = pi_digits[pi_index % MONSTER44_PI_DIGITS];
    int prev_pi = (pi_index > 0) ? pi_digits[(pi_index-1) % MONSTER44_PI_DIGITS] : pi_val;
    result.layer = current_layer;
    double harmonic_angle = (atom * HARMONIC_DENOMINATOR) - floor(atom * HARMONIC_DENOMINATOR);
    result.angle = fmod((atom + pi_val + harmonic_angle * 360.0) * 72.0, 360.0);
    calc_wuxing_energy(pi_val, context, result.wuxing_energy);
    result.thermo_direction = calc_thermo(prev_pi, pi_val);
    result.entropy_delta = pi_val - prev_pi;
    current_layer++; pi_index++;
    if (current_layer % MONSTER44_CYCLE_LENGTH == 0) m44_contract_force();
    return result;
}
void m44_contract_force(void) { printf("[Monster44] 全息收缩 @ 层 %d\n", current_layer); }
void m44_reset(void) { pi_index = 0; current_layer = 0; }
int m44_layer_count(void) { return current_layer; }
