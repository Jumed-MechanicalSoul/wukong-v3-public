#include <stdio.h>
#include <string.h>
#include <math.h>
#include "taiji_mixer.h"
#include "fingerprint.h"
static double center_weight = TAIJI_CENTER_WEIGHT;
static double side_weight   = TAIJI_SIDE_WEIGHT;
static RiemannCurvature global_curvature = {0};
void taiji_mixer_init(void) { center_weight=TAIJI_CENTER_WEIGHT; side_weight=TAIJI_SIDE_WEIGHT; memset(&global_curvature,0,sizeof(global_curvature)); }
static double compute_ricci_scalar(const double deviations[8]) { double sum=0.0; for (int i=0;i<8;i++) sum+=deviations[i]*deviations[i]; return sqrt(sum/8.0); }
static void update_connection_coeffs(const double phases[5]) { for (int i=0;i<5;i++) for (int j=0;j<5;j++) global_curvature.connection_coeff[i][j]=cos(phases[i]-phases[j]); }
GlobalState taiji_mix(const int fingerprints[8], const JiuGongPos predictions[8]) {
    GlobalState gs={0};
    for (int i=0;i<HEX_COUNT;i++) gs.hexagram_state[i]=TAIJI_BASELINE;
    double deviations[8]={0};
    for (int i=0;i<8;i++) {
        if (fingerprints[i]<0 || fingerprints[i]>=512) continue;
        int hex_id=fingerprint_hex_id(fingerprints[i]), pattern=fingerprint_pattern(fingerprints[i]);
        deviations[i]=((double)pattern-3.5)/7.0;
        double transported=deviations[i]*(1.0-global_curvature.ricci_scalar*0.1);
        gs.hexagram_state[hex_id]+=transported*side_weight;
    }
    double phases[5]={PENTAGRAM_ANGLE_MU,PENTAGRAM_ANGLE_HUO,PENTAGRAM_ANGLE_TU,PENTAGRAM_ANGLE_JIN,PENTAGRAM_ANGLE_SHUI};
    update_connection_coeffs(phases);
    global_curvature.ricci_scalar=compute_ricci_scalar(deviations);
    for (int i=0;i<HEX_COUNT;i++) {
        gs.hexagram_state[i]=gs.hexagram_state[i]*(1.0-center_weight)+TAIJI_BASELINE*center_weight;
        SAFE_CLAMP(gs.hexagram_state[i],0.0,1.0);
    }
    gs.vitality=1.0-global_curvature.ricci_scalar;
    gs.circulation=1.0-global_curvature.ricci_scalar*0.5;
    gs.global_coherence=1.0-global_curvature.ricci_scalar*0.8;
    SAFE_CLAMP(gs.vitality,0.0,1.0); SAFE_CLAMP(gs.circulation,0.0,1.0); SAFE_CLAMP(gs.global_coherence,0.0,1.0);
    (void)predictions;
    return gs;
}
GlobalState taiji_mix_single(int fingerprint, double deviation) {
    GlobalState gs={0};
    for (int i=0;i<HEX_COUNT;i++) gs.hexagram_state[i]=TAIJI_BASELINE;
    int hex_id=fingerprint_hex_id(fingerprint), pattern=fingerprint_pattern(fingerprint);
    double impact=((double)pattern-3.5)/7.0+deviation*0.5; SAFE_CLAMP(impact,-0.5,0.5);
    double transported=impact*(1.0-global_curvature.ricci_scalar*0.05);
    gs.hexagram_state[hex_id]=TAIJI_BASELINE+transported; SAFE_CLAMP(gs.hexagram_state[hex_id],0.0,1.0);
    gs.vitality=1.0-fabs(transported); gs.circulation=1.0-fabs(transported)*0.5; gs.global_coherence=1.0-fabs(transported)*0.8;
    SAFE_CLAMP(gs.vitality,0.0,1.0); SAFE_CLAMP(gs.circulation,0.0,1.0); SAFE_CLAMP(gs.global_coherence,0.0,1.0);
    return gs;
}
void taiji_set_weights(double cw, double sw) { center_weight=cw; side_weight=sw; }
RiemannCurvature taiji_get_curvature(void) { return global_curvature; }
void taiji_repair_curvature(double repair_strength) { global_curvature.ricci_scalar*=(1.0-repair_strength); SAFE_CLAMP(global_curvature.ricci_scalar,0.0,1.0); global_curvature.geodesic_deviation*=(1.0-repair_strength*0.5); }
