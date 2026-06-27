#ifndef JIUGONG_H
#define JIUGONG_H
#include "config.h"
typedef struct { int fingerprint, next_position, timestamp; double deviation_speed; } HistoryRecord;
typedef struct { SphericalPos position; int fingerprint; double curvature_at_point; SphericalPos geodesic_tangent; int timestamp; } GeodesicRecord;
void jiugong_init(void);
JiuGongPos jiugong_locate(WuXing type, double deviation);
void jiugong_store(JiuGongPos pos, int fingerprint, double speed);
JiuGongPos jiugong_predict(JiuGongPos current, int fingerprint, double speed);
void jiugong_feedback(JiuGongPos prev_pos, int prev_fingerprint, JiuGongPos actual_next);
int  jiugong_history_count(JiuGongPos pos);
void jiugong_dump(void);
void jiugong_fractal_init(void);
FractalNode* jiugong_get_root(void);
FractalNode* jiugong_build_fractal_tree(int max_depth);
SphericalPos jiugong_locate_fractal(FractalNode *root, WuXing type, double deviation, int *found_depth);
void jiugong_store_geodesic(SphericalPos pos, int fingerprint, RiemannCurvature *curvature);
SphericalPos jiugong_predict_geodesic(SphericalPos current, int fingerprint, RiemannCurvature *curvature);
void jiugong_fractal_dump(FractalNode *root, int depth);
#endif
