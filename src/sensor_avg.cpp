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

// ========== Exercise 3: Humidity level with 1% hysteresis ==========
static const float H_DRY    = 30.0f;
static const float H_HUMID  = 60.0f;
static const float H_DANGER = 70.0f;
static const float H_HYST   = 1.0f;

enum HumState { HS_OK, HS_DRY, HS_HUMID, HS_DANGER };

static const char *humStateToStr(HumState s)
{
  switch (s)
  {
    case HS_DRY:    return "dry";
    case HS_HUMID:  return "humid";
    case HS_DANGER: return "danger";
    default:        return "ok";
  }
}

const char *humLevel(float h)
{
  static bool initialized = false;
  static HumState current = HS_OK;
  HumState next = current;

  if (!initialized)
  {
    if (h < H_DRY)          next = HS_DRY;
    else if (h >= H_DANGER) next = HS_DANGER;
    else if (h >= H_HUMID)  next = HS_HUMID;
    else                    next = HS_OK;
    initialized = true;
    current = next;
    return humStateToStr(current);
  }

  switch (current)
  {
    case HS_DRY:
      if (h >= H_DANGER)            next = HS_DANGER;
      else if (h >= H_HUMID)        next = HS_HUMID;
      else if (h >= H_DRY + H_HYST) next = HS_OK;
      break;

    case HS_OK:
      if (h < H_DRY)                next = HS_DRY;
      else if (h >= H_DANGER)       next = HS_DANGER;
      else if (h >= H_HUMID)        next = HS_HUMID;
      break;

    case HS_HUMID:
      if (h >= H_DANGER)              next = HS_DANGER;
      else if (h < H_DRY)             next = HS_DRY;
      else if (h < H_HUMID - H_HYST)  next = HS_OK;
      break;

    case HS_DANGER:
      if (h < H_DRY)                  next = HS_DRY;
      else if (h < H_HUMID - H_HYST)  next = HS_OK;
      else if (h < H_DANGER - H_HYST) next = HS_HUMID;
      break;
  }

  if (next != current)
  {
    Serial.printf("[HUM] level %s -> %s (%.1f %%)\n",
                  humStateToStr(current), humStateToStr(next), h);
    current = next;
  }

  return humStateToStr(current);
}