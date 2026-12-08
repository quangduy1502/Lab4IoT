#include "sensor_avg.h"

#define AVG_N 10
static float temp_buf[AVG_N], hum_buf[AVG_N];
static int buf_idx = 0, buf_count = 0;
SemaphoreHandle_t xSensorMutex = NULL; // tạo trong setup()

void addSample(float t, float h)
{
  // TODO 1: lấy (take) xSensorMutex
  if (xSemaphoreTake(xSensorMutex, portMAX_DELAY) == pdTRUE)
  {
    // TODO 2: lưu t và h tại buf_idx, tăng buf_idx quay vòng, tăng buf_count tối đa đến AVG_N
    temp_buf[buf_idx] = t;
    hum_buf[buf_idx]  = h;
    buf_idx = (buf_idx + 1) % AVG_N;
    if (buf_count < AVG_N)
    {
      buf_count++;
    }

    // TODO 3: trả (give) xSensorMutex
    xSemaphoreGive(xSensorMutex);
  }
}

bool getAverage(float *t_avg, float *h_avg)
{
  // TODO 4 & 5: trong vùng giữ mutex, kiểm tra buf_count == 0, rồi tính trung bình buf_count mẫu đầu
  if (xSemaphoreTake(xSensorMutex, portMAX_DELAY) == pdTRUE)
  {
    if (buf_count == 0)
    {
      xSemaphoreGive(xSensorMutex);
      return false;
    }

    float t_sum = 0.0f, h_sum = 0.0f;
    for (int i = 0; i < buf_count; i++)
    {
      t_sum += temp_buf[i];
      h_sum += hum_buf[i];
    }
    *t_avg = t_sum / buf_count;
    *h_avg = h_sum / buf_count;

    xSemaphoreGive(xSensorMutex);
    return true;
  }
  return false;
}