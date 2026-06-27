#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "jiugong.h"
static HistoryRecord *history[JIUGONG_COUNT];
static int history_count[JIUGONG_COUNT], history_capacity[JIUGONG_COUNT];
void jiugong_init(void) { for (int i=0;i<JIUGONG_COUNT;i++) { history[i]=NULL; history_count[i]=0; history_capacity[i]=0; } }
JiuGongPos jiugong_locate(WuXing type, double deviation) {
    JiuGongPos base;
    switch (type) {
        case WU_MU: base = JIU_E; break;
        case WU_HUO: base = JIU_S; break;
        case WU_TU: base = JIU_C; break;
        case WU_JIN: base = JIU_W; break;
        case WU_SHUI: base = JIU_N; break;
        default: base = JIU_C;
    }
    if (base == JIU_C) {
        if (deviation > 0.3) return JIU_S;
        else if (deviation < -0.3) return JIU_N;
        else if (deviation > 0.1) return JIU_E;
        else if (deviation < -0.1) return JIU_W;
        else return JIU_C;
    }
    if (deviation > 0.25) return (JiuGongPos)((base + 1) % 8);
    if (deviation < -0.25) return (JiuGongPos)((base + 7) % 8);
    return base;
}
void jiugong_store(JiuGongPos pos, int fingerprint, double speed) {
    if (pos<0 || pos>=JIUGONG_COUNT) return;
    if (history_count[pos] >= history_capacity[pos]) {
        if (history_capacity[pos] < HISTORY_MAX_PER_POS) {
            int new_cap = history_capacity[pos]==0 ? 64 : history_capacity[pos]*2;
            if (new_cap > HISTORY_MAX_PER_POS) new_cap = HISTORY_MAX_PER_POS;
            HistoryRecord *tmp = realloc(history[pos], new_cap * sizeof(HistoryRecord));
            if (!tmp) return;
            history[pos] = tmp; history_capacity[pos] = new_cap;
        } else {
            for (int i=1; i<history_count[pos]; i++)
                history[pos][i-1] = history[pos][i];
            history_count[pos]--;
        }
    }
    HistoryRecord *rec = &history[pos][history_count[pos]++];
    rec->fingerprint = fingerprint; rec->next_position = (int)pos;
    rec->timestamp = history_count[pos]; rec->deviation_speed = speed;
}
JiuGongPos jiugong_predict(JiuGongPos current, int fingerprint, double speed) {
    if (current<0 || current>=JIUGONG_COUNT) return JIU_C;
    int best_match=-1; double best_sim=0.0;
    for (int i=0;i<history_count[current];i++) {
        double sim = 1.0 - (double)abs(history[current][i].fingerprint - fingerprint)/512.0;
        if (sim>=SIMILARITY_THRESHOLD && sim>best_sim) { best_sim=sim; best_match=i; }
    }
    JiuGongPos pred;
    if (best_match>=0) {
        pred = (JiuGongPos)history[current][best_match].next_position;
        if (speed>0.5 && pred<8) pred = (JiuGongPos)(pred+1);
        else if (speed<-0.5 && pred>0) pred = (JiuGongPos)(pred-1);
    } else {
        if (speed>0.3) pred = (JiuGongPos)((current+1)%8);
        else if (speed<-0.3) pred = (JiuGongPos)((current+7)%8);
        else pred = current;
    }
    return pred;
}
void jiugong_feedback(JiuGongPos prev_pos, int prev_fingerprint, JiuGongPos actual_next) {
    if (prev_pos<0 || prev_pos>=JIUGONG_COUNT) return;
    for (int i=history_count[prev_pos]-1; i>=0; i--)
        if (history[prev_pos][i].fingerprint == prev_fingerprint) { history[prev_pos][i].next_position = (int)actual_next; return; }
}
int jiugong_history_count(JiuGongPos pos) { return (pos>=0 && pos<JIUGONG_COUNT) ? history_count[pos] : 0; }
void jiugong_dump(void) {
    const char *names[] = {"東南","南","西南","東","中","西","東北","北","西北"};
    printf("═══ 九宮狀態 ═══\n");
    for (int i=0;i<JIUGONG_COUNT;i++) printf("  %s(%d筆)\n", names[i], history_count[i]);
    printf("═══════════════\n");
}
static FractalNode *fractal_root = NULL;
static GeodesicRecord *geodesic_history = NULL;
static int geodesic_count = 0, geodesic_capacity = 0;
static double pentagram_angle(WuXing type) {
    switch(type) {
        case WU_MU: return PENTAGRAM_ANGLE_MU;
        case WU_HUO: return PENTAGRAM_ANGLE_HUO;
        case WU_TU: return PENTAGRAM_ANGLE_TU;
        case WU_JIN: return PENTAGRAM_ANGLE_JIN;
        case WU_SHUI: return PENTAGRAM_ANGLE_SHUI;
        default: return 0.0;
    }
}
FractalNode* jiugong_build_fractal_tree(int max_depth) {
    if (max_depth<=0) return NULL;
    FractalNode *node = calloc(1, sizeof(FractalNode));
    if (!node) return NULL;
    node->depth = max_depth; node->element = WU_TU; node->pentagram_angle = pentagram_angle(WU_TU);
    for (int i=0;i<PENTAGRAM_VERTICES;i++) {
        node->children[i] = jiugong_build_fractal_tree(max_depth-1);
        if (node->children[i]) {
            node->children[i]->element = (WuXing)i;
            node->children[i]->pentagram_angle = pentagram_angle((WuXing)i);
            node->children[i]->curvature = node->curvature + sin(pentagram_angle((WuXing)i) * max_depth);
            node->children[i]->fingerprint_offset = (node->fingerprint_offset * 5 + i) % 512;
        }
    }
    return node;
}
SphericalPos jiugong_locate_fractal(FractalNode *root, WuXing type, double deviation, int *found_depth) {
    SphericalPos result = {0,0,1.0};
    if (!root) return result;
    FractalNode *current = root; int depth=0; double angle=pentagram_angle(type), acc_curv=0.0;
    while (current && depth<MAX_FRACTAL_DEPTH) {
        depth++;
        double local_dev = deviation * exp(-acc_curv*0.1);
        int child_idx = ((int)(angle / (2.0*M_PI/5.0)) + (int)(fabs(local_dev)*10.0)) % PENTAGRAM_VERTICES;
        acc_curv += current->curvature;
        if (fabs(local_dev) < MIN_DEVIATION_THRESHOLD * depth) break;
        if (current->children[child_idx]) { current = current->children[child_idx]; angle += current->pentagram_angle * 0.1; }
        else break;
    }
    result.theta = fmod(angle, M_PI); result.phi = fmod(acc_curv, 2.0*M_PI);
    result.radius = 1.0 + fabs(deviation)*10.0;
    if (found_depth) *found_depth = depth;
    return result;
}
void jiugong_store_geodesic(SphericalPos pos, int fingerprint, RiemannCurvature *curvature) {
    if (geodesic_count >= geodesic_capacity) {
        geodesic_capacity = (geodesic_capacity==0) ? 1024 : geodesic_capacity*2;
        geodesic_history = realloc(geodesic_history, geodesic_capacity * sizeof(GeodesicRecord));
    }
    geodesic_history[geodesic_count].position = pos;
    geodesic_history[geodesic_count].fingerprint = fingerprint;
    geodesic_history[geodesic_count].curvature_at_point = curvature->ricci_scalar;
    geodesic_history[geodesic_count].geodesic_tangent.theta = cos(pos.phi) * GEODESIC_STEP;
    geodesic_history[geodesic_count].geodesic_tangent.phi = sin(pos.theta) * GEODESIC_STEP;
    geodesic_history[geodesic_count].timestamp = geodesic_count;
    geodesic_count++;
}
SphericalPos jiugong_predict_geodesic(SphericalPos current, int fingerprint, RiemannCurvature *curvature) {
    SphericalPos pred = {0,0,1.0};
    double ricci_factor = 1.0 - curvature->ricci_scalar * 0.5;
    SAFE_CLAMP(ricci_factor, 0.5, 1.5);
    pred.theta = fmod(current.theta + GEODESIC_STEP * ricci_factor, M_PI);
    pred.phi = fmod(current.phi + GEODESIC_STEP * ricci_factor * sin(current.theta), 2.0*M_PI);
    pred.radius = current.radius * ricci_factor;
    for (int i=0;i<geodesic_count;i++) {
        if (abs(geodesic_history[i].fingerprint - fingerprint) < 50) {
            pred.theta += geodesic_history[i].geodesic_tangent.theta * 0.1;
            pred.phi += geodesic_history[i].geodesic_tangent.phi * 0.1;
            break;
        }
    }
    SAFE_CLAMP(pred.theta, 0.0, M_PI); SAFE_CLAMP(pred.phi, 0.0, 2.0*M_PI);
    return pred;
}
void jiugong_fractal_init(void) {
    fractal_root = jiugong_build_fractal_tree(MAX_FRACTAL_DEPTH);
    geodesic_count = 0; geodesic_capacity = 1024;
    geodesic_history = calloc(geodesic_capacity, sizeof(GeodesicRecord));
}
FractalNode* jiugong_get_root(void) { return fractal_root; }
void jiugong_fractal_dump(FractalNode *root, int depth) {
    if (!root || depth>3) return;
    printf("%*s[%d] 五行:%d 角度:%.2f 曲率:%.4f 指纹偏移:%d\n", depth*2, "", depth, root->element, root->pentagram_angle, root->curvature, root->fingerprint_offset);
    for (int i=0;i<PENTAGRAM_VERTICES;i++) jiugong_fractal_dump(root->children[i], depth+1);
}
