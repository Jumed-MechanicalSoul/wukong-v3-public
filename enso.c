#include <stdio.h>
#include <string.h>
#include <math.h>
#include "enso.h"
void enso_init(UniversalState *s) {
    memset(s,0,sizeof(UniversalState));
    for (int i=0;i<64;i++) { s->hexagram_state[i]=0.5; s->qcells[i].hex_id=i; s->qcells[i].coherence=0.98; s->qcells[i].frequency=1.0; s->qcells[i].state=Q_COHERENT; s->stem_cell_freq[i]=1.0; }
    for (int i=0;i<16;i++) { s->reserve[i]=1.0; s->flow[i]=1.0; s->signal[i]=1.0; }
    s->circulation=1.0; s->vitality=1.0; s->global_coherence=0.98;
}
void enso_absorb_global(UniversalState *s, const double hexagram_state[64]) {
    for (int i=0;i<64;i++) { double val=hexagram_state[i]; SAFE_CLAMP(val,0.0,1.0); s->hexagram_state[i]=s->hexagram_state[i]*0.7+val*0.3; SAFE_DOUBLE(s->hexagram_state[i]); }
}
void enso_full_cycle(UniversalState *s, double dt) {
    double total_dev=0.0; s->current_period_position+=dt;
    for (int i=0;i<64;i++) { double dev=fabs(s->hexagram_state[i]-0.5); total_dev+=dev; if (dev>0.25) s->qcells[i].state=Q_LOCKED; }
    double avg_dev=total_dev/64.0;
    double new_vit=s->vitality*0.7+(1.0-avg_dev*2.0)*0.3; SAFE_CLAMP(new_vit,0.0,1.0); s->vitality=new_vit;
    s->circulation=s->vitality*0.8+s->circulation*0.2; SAFE_CLAMP(s->circulation,0.0,1.0);
    s->global_coherence=s->vitality*0.6+s->circulation*0.4; SAFE_CLAMP(s->global_coherence,0.0,1.0);
    if (s->vitality<QUANTUM_LOCK_THRESHOLD) {
        s->vitality=TAIJI_BASELINE;
        for (int i=0;i<64;i++) { s->hexagram_state[i]=TAIJI_BASELINE; s->qcells[i].state=Q_COHERENT; }
        s->circulation=1.0; s->global_coherence=0.98;
    }
}
UniversalReport enso_diagnose(UniversalState *s) {
    UniversalReport r={0}; r.vitality=s->vitality; r.circulation=s->circulation; r.global_coherence=s->global_coherence;
    double devs[64]; int indices[64];
    for (int i=0;i<64;i++) { devs[i]=fabs(s->hexagram_state[i]-0.5); indices[i]=i; }
    for (int i=0;i<5;i++) {
        for (int j=i+1;j<64;j++) if (devs[indices[j]]>devs[indices[i]]) { int tmp=indices[i]; indices[i]=indices[j]; indices[j]=tmp; }
        r.top_deviations[i]=indices[i];
    }
    for (int i=0;i<64;i++) { if (s->qcells[i].state==Q_LOCKED) r.locked_count++; if (s->qcells[i].state==Q_REPAIRED) r.repaired_count++; }
    r.confidence=1.0-(r.locked_count/64.0);
    r.crisis_flag=(s->vitality<QUANTUM_LOCK_THRESHOLD)?1:0;
    return r;
}
