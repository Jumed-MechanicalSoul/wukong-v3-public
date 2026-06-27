#ifndef WUKONG_CONFIG_H
#define WUKONG_CONFIG_H
#include <math.h>
#include <time.h>
#define WUKONG_VERSION_MAJOR 3
#define WUKONG_VERSION_MINOR 0
#define WUKONG_VERSION_PATCH 0
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif
#define INV_6PI (1.0/(6.0*M_PI))
#define INV_SQRT2 (1.0/1.4142135623730951)
#define LOCKED_RECOVERY_RATIO (1.0-INV_SQRT2)
#define TAIJI_BASELINE 0.5
#define WUXING_COUNT 5
typedef enum { WU_MU=0, WU_HUO=1, WU_TU=2, WU_JIN=3, WU_SHUI=4 } WuXing;
typedef enum { JIU_ES=0, JIU_S=1, JIU_WS=2, JIU_E=3, JIU_C=4, JIU_W=5, JIU_EN=6, JIU_N=7, JIU_WN=8 } JiuGongPos;
#define JIUGONG_COUNT 9
#define MONSTER44_CYCLE_LENGTH 12
#define MONSTER44_PI_DIGITS 10000
#define HEX_COUNT 64
#define PATTERN_COUNT 8
#define FINGERPRINT_MAX 512
#define HISTORY_MAX_PER_POS 10000
#define SIMILARITY_THRESHOLD 0.85
#define TAIJI_CENTER_WEIGHT 0.5
#define TAIJI_SIDE_WEIGHT (TAIJI_CENTER_WEIGHT/8.0)
#define MAX_VARIABLES 256
#define MAX_MODULES 72
#define OBS_BUFFER_SIZE 5
#define MIRROR_COUNT 4
#define QUANTUM_LOCK_THRESHOLD 0.55
#define SAFE_CLAMP(v,lo,hi) do { double _t=(v); if(isnan(_t)||isinf(_t)) _t=(lo); if(_t<(lo)) _t=(lo); if(_t>(hi)) _t=(hi); (v)=_t; } while(0)
#define SAFE_DOUBLE(v) do { if(isnan(v)||isinf(v)) (v)=0.0; } while(0)
#define ENABLE_CRYSTAL_LATTICE 1
#define ENABLE_HOLOGRAPHIC 1
#define ENABLE_YUANSHEN 1
#define ENABLE_WORMHOLE 1
#define ER_EPR_COEFF 0.618
#define LATTICE_MAX_NODES 512
#define LATTICE_TOPOLOGY_UPDATE_RATE 0.1
#define HOLO_RADIAL_BINS 12
#define HOLO_MIN_SURFACE_EPS 1e-4
#define HUIGUANG_TRIGGER_VITALITY 0.55
#define HUIGUANG_DURATION_CYCLES 10
#define PENTAGRAM_VERTICES 5
#define MAX_FRACTAL_DEPTH 12
#define MIN_DEVIATION_THRESHOLD 0.001
#define PENTAGRAM_ANGLE_MU 0.0
#define PENTAGRAM_ANGLE_HUO (2.0*M_PI/5.0)
#define PENTAGRAM_ANGLE_TU (4.0*M_PI/5.0)
#define PENTAGRAM_ANGLE_JIN (6.0*M_PI/5.0)
#define PENTAGRAM_ANGLE_SHUI (8.0*M_PI/5.0)
#define CURVATURE_DIMENSION 3
#define RICCI_THRESHOLD 0.15
#define GEODESIC_STEP 0.01
typedef struct { double theta, phi, radius; } SphericalPos;
typedef struct FractalNode { WuXing element; double pentagram_angle, curvature; struct FractalNode *children[5]; int depth, fingerprint_offset; } FractalNode;
typedef struct { double ricci_scalar, connection_coeff[5][5], geodesic_deviation; } RiemannCurvature;
#endif
