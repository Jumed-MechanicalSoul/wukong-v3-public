#include <stdio.h>
#include <string.h>
#include <math.h>
#include "config.h"
#include "quantum_tuner.h"

void qt_init(QuantumTuner *qt) { memset(qt,0,sizeof(QuantumTuner)); qt->intensity=0.8; qt->frequency_hz=1e12; qt->duration_ms=1000.0; }
void qt_set_mode(QuantumTuner *qt, QuantumMode mode) {
    qt->mode=mode;
    switch(mode) {
        case Q_BIOPHOTON: qt->frequency_hz=1e12; qt->duration_ms=1000.0; break;
        case Q_TERAHERTZ: qt->frequency_hz=1e12; qt->duration_ms=500.0; break;
        case Q_GAMMA_RESONANCE: qt->frequency_hz=40.0; qt->duration_ms=2000.0; break;
        case Q_HRV_COHERENCE: qt->frequency_hz=0.1; qt->duration_ms=5000.0; break;
        case Q_TWISTED_LIGHT: qt->frequency_hz=1e15; qt->duration_ms=100.0; break;
        case Q_ZERO_POINT: qt->frequency_hz=1e16; qt->duration_ms=100.0; break;
        case Q_STATISTICAL_FREEZE: qt->frequency_hz=0.0; qt->duration_ms=10000.0; break;
        case Q_SCHRODINGER_CAT: qt->frequency_hz=0.0; qt->duration_ms=500.0; break;
        case Q_HIGH_TEMP_CAT: qt->frequency_hz=0.0; qt->duration_ms=300.0; break;
        case Q_TUNNELING: qt->frequency_hz=1e15; qt->duration_ms=300.0; break;
        case Q_ENTANGLEMENT_TELEPORT: qt->frequency_hz=0.0; qt->duration_ms=100.0; break;
        case Q_QUANTUM_WALK: qt->frequency_hz=0.0; qt->duration_ms=500.0; break;
        case Q_AB_CAGE: qt->frequency_hz=0.0; qt->duration_ms=200.0; break;
        case Q_CHAOS_CONTROL: qt->frequency_hz=0.0; qt->duration_ms=1000.0; break;
        case Q_ZITTERBEWEGUNG: qt->frequency_hz=1.55e21; qt->duration_ms=10.0; break;
        case Q_LATTICE_RECONNECT: qt->frequency_hz=142857.0; qt->duration_ms=500.0; break;
        case Q_HOLOGRAPHIC_PROJECT: qt->frequency_hz=1e9; qt->duration_ms=200.0; break;
        case Q_HUIGUANG_REFLECT: qt->frequency_hz=0.618e-3; qt->duration_ms=3000.0; break;
    }
}
void qt_apply(QuantumTuner *qt, double *vitality) {
    double I=qt->intensity;
    switch(qt->mode) {
        case Q_BIOPHOTON: *vitality+=0.05*I; break;
        case Q_GAMMA_RESONANCE: *vitality+=0.08*I; break;
        case Q_STATISTICAL_FREEZE: if(*vitality<0.5) *vitality=0.5; break;
        case Q_ZERO_POINT: *vitality+=0.1*I; break;
        case Q_SCHRODINGER_CAT: *vitality+=0.03*I; break;
        case Q_TUNNELING: *vitality+=0.06*I; break;
        case Q_ENTANGLEMENT_TELEPORT: *vitality+=0.04*I; break;
        case Q_CHAOS_CONTROL: if(*vitality<0.7) *vitality=0.7; break;
        case Q_LATTICE_RECONNECT: *vitality+=0.12*I; break;
        case Q_HOLOGRAPHIC_PROJECT: *vitality+=0.05*I; break;
        case Q_HUIGUANG_REFLECT: *vitality=fmin(1.0, *vitality+0.2*I); break;
        default: *vitality+=0.02*I;
    }
    SAFE_CLAMP(*vitality,0.0,1.0);
    qt->achieved_coherence=*vitality;
    qt->fidelity=*vitality*100.0;
    qt->cycle_count=(int)(qt->duration_ms/1000.0*qt->frequency_hz);
}
const char* qt_mode_name(QuantumMode mode) {
    const char* names[]={"生物光子","太赫兹","γ波共振(心流)","心率相干","扭曲光OAM","零点场耦合","统计冻结","薛定谔猫","高温猫态","量子隧穿","纠缠传态","量子漫步","AB囚禁","量子混沌→有序","Zitterbewegung","晶格重连态","全息投影态","回光反照态"};
    return names[mode];
}
void qt_report(QuantumTuner *qt) {
    printf("\n═══ ⚛️ 量子态操作报告 ═══\n");
    printf("  模式     : %s\n", qt_mode_name(qt->mode));
    printf("  强度     : %.2f\n", qt->intensity);
    printf("  频率     : %.2e Hz\n", qt->frequency_hz);
    printf("  达成相干 : %.4f\n", qt->achieved_coherence);
    printf("  保真度   : %.1f%%\n", qt->fidelity);
    printf("═══════════════════════════\n");
}
