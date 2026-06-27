#ifndef WUXING_TABLE_H
#define WUXING_TABLE_H
#include "config.h"
void wuxing_init(void);
WuXing wuxing_classify(const char *data_name);
void wuxing_register(const char *data_name, WuXing type);
void wuxing_unregister(const char *data_name);
void wuxing_dump(void);
#endif
