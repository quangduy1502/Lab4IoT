#include "sensor_avg.h"
#include "global.h"
#include "mainserver.h"

// Chờ tín hiệu "Internet sẵn sàng"
void internet_task(void *pvParameters)
{
  while (1) {
    // Bị chặn tại đây cho đến khi main_server_task gọi xSemaphoreGive()
    if (xSemaphoreTake(xBinarySemaphoreInternet, portMAX_DELAY) == pdTRUE) {
      Serial.println("[NET] Internet ready");
      // Bài tập 5: kết nối tới CoreIOT và gửi dữ liệu tại đây
    }
  }
}

// Tác vụ cảm biến giả lập: dùng tạm cho đến khi tác vụ DHT20 của LAB2 sẵn sàng
void sensor_task(void *pvParameters)
{
  int sample_no = 0;
  while (1) {
    float t_raw = 28.0 + random(0, 300) / 100.0; // 28.00..30.99
    float h_raw = 60.0 + random(0, 500) / 100.0; // 60.00..64.99

    glob_temperature = t_raw;
    glob_humidity = h_raw;
    addSample(t_raw, h_raw);

    float t_avg = 0.0f, h_avg = 0.0f;
    if (getAverage(&t_avg, &h_avg)) {
      sample_no++;
      humLevel(h_avg); // cập nhật mức độ ẩm & chỉ in Serial khi đổi mức
      Serial.printf("[#%02d] Raw: T=%.2f C, H=%.2f %% | Avg(10): T=%.2f C, H=%.2f %%\n",
                    sample_no, t_raw, h_raw, t_avg, h_avg);
    }
    vTaskDelay(pdMS_TO_TICKS(2000));
  }
}

void setup()
{
  Serial.begin(115200);
  // 1) Tạo semaphore & mutex TRƯỚC khi bất kỳ tác vụ nào sử dụng nó
  xBinarySemaphoreInternet = xSemaphoreCreateBinary();
  xSensorMutex = xSemaphoreCreateMutex();

  // 2) Khởi động các tác vụ
  xTaskCreate(main_server_task, "server", 8192, NULL, 2, NULL);
  xTaskCreate(internet_task, "internet", 4096, NULL, 1, NULL);
  xTaskCreate(sensor_task, "sensor", 4096, NULL, 1, NULL);
}

void loop() { vTaskDelay(pdMS_TO_TICKS(1000)); } // không có gì để làm
