#ifndef ENSO_H
#define ENSO_H
#include "config.h"
typedef enum { Q_COHERENT=0, Q_LOCKED, Q_DECOHERENT, Q_REPAIRED } QuantumState;
typedef struct { int hex_id; double coherence, frequency, phase, entropy; QuantumState state; double lock_duration; } QuantumCell;
typedef struct { double hexagram_state[64], reserve[16], flow[16], signal[16]; double circulation, vitality, deviation_duration[64]; int locked[64]; QuantumCell qcells[64]; double stem_cell_freq[64], global_coherence; } MirrorLayer;
typedef struct { double hexagram_state[64], reserve[16], flow[16], signal[16]; double circulation, vitality, obs_buf[5][64], current_period_position; QuantumCell qcells[64]; double stem_cell_freq[64], global_coherence; MirrorLayer mirrors[4]; double mirror_sync_weight; int pending_decisions, duplicate_pairs[64][2]; } UniversalState;
typedef struct { double vitality, circulation, global_coherence; int top_deviations[5], locked_count, repaired_count; double confidence; int crisis_flag; } UniversalReport;
void enso_init(UniversalState *s);
void enso_absorb_global(UniversalState *s, const double hexagram_state[64]);
void enso_full_cycle(UniversalState *s, double dt);
UniversalReport enso_diagnose(UniversalState *s);
#endif
