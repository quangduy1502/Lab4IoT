#ifndef __SENSOR_AVG_H__
#define __SENSOR_AVG_H__

#include <Arduino.h>

extern SemaphoreHandle_t xSensorMutex;

void addSample(float t, float h);
bool getAverage(float *t_avg, float *h_avg);

#endif