#ifndef JIUGONG_DATA_INTERFACE_H
#define JIUGONG_DATA_INTERFACE_H

// 预留九宫数据接口，待与峰哥公司对接
// 数据类型：股票、医疗、物流等结构化数据

typedef struct {
    int fingerprint;
    double timestamp;
    double value[8];
} DataPoint;

// 需要峰哥提供的数据源回调
void jiugong_feed_data(DataPoint *dp, int count);
void jiugong_train_predictor(void);

#endif
