#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "wuxing_table.h"
typedef struct WuxingEntry { char *name; WuXing type; struct WuxingEntry *next; } WuxingEntry;
static WuxingEntry *head = NULL;
static void load_defaults(void) {
    wuxing_register("股價", WU_JIN); wuxing_register("匯率", WU_JIN); wuxing_register("利率", WU_JIN);
    wuxing_register("黃金", WU_JIN); wuxing_register("金屬", WU_JIN); wuxing_register("溫度", WU_HUO);
    wuxing_register("能源", WU_HUO); wuxing_register("電力", WU_HUO); wuxing_register("熱量", WU_HUO);
    wuxing_register("火災", WU_HUO); wuxing_register("房地產", WU_TU); wuxing_register("農業", WU_TU);
    wuxing_register("人口", WU_TU); wuxing_register("建築", WU_TU); wuxing_register("教育", WU_MU);
    wuxing_register("森林", WU_MU); wuxing_register("成長率", WU_MU); wuxing_register("醫療", WU_MU);
    wuxing_register("降雨量", WU_SHUI); wuxing_register("交通", WU_SHUI); wuxing_register("網路流量", WU_SHUI);
    wuxing_register("貿易", WU_SHUI);
}
void wuxing_init(void) { head = NULL; load_defaults(); }
WuXing wuxing_classify(const char *data_name) {
    if (!data_name) return WU_TU;
    for (WuxingEntry *cur = head; cur; cur = cur->next)
        if (strstr(data_name, cur->name)) return cur->type;
    return WU_TU;
}
void wuxing_register(const char *name, WuXing type) {
    if (!name) return;
    for (WuxingEntry *cur = head; cur; cur = cur->next)
        if (strcmp(cur->name, name) == 0) { cur->type = type; return; }
    WuxingEntry *e = malloc(sizeof(WuxingEntry));
    if (!e) return;
    e->name = malloc(strlen(name)+1);
    if (!e->name) { free(e); return; }
    strcpy(e->name, name); e->type = type; e->next = head; head = e;
}
void wuxing_unregister(const char *name) {
    WuxingEntry *prev = NULL, *cur = head;
    while (cur && strcmp(cur->name, name)) { prev = cur; cur = cur->next; }
    if (!cur) return;
    if (prev) prev->next = cur->next; else head = cur->next;
    free(cur->name); free(cur);
}
void wuxing_dump(void) {
    const char *names[] = {"木","火","土","金","水"};
    printf("═══ 五型資料表 ═══\n");
    for (WuxingEntry *cur = head; cur; cur = cur->next)
        printf("  %-16s → %s\n", cur->name, names[cur->type]);
    printf("══════════════════\n");
}
