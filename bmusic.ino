#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

#include "touchpad.h"
#include "touchpad_obj.h"
#include "touch_slide.h"
static CTouchPadSlide *tp_slide = NULL;

QueueHandle_t q_touch = NULL;
#include <stdio.h>
#include <string.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "esp_event.h"
#include "esp_log.h"
#include "esp_system.h"
static void evb_touch_init(void *arg)
{
     touch_evt_t evt;
     if (q_touch == NULL)
     {
          q_touch = xQueueCreate(10, sizeof(touch_evt_t));
     }
     Serial.println("evb_touch_init");
     evb_touch_seq_slide_init_then_run();
     Serial.println("evb_touch_seq_slide_init_then_run ok");
     while (1)
     {
          portBASE_TYPE ret = xQueueReceive(q_touch, &evt, portMAX_DELAY);
     }
}

// AnalogAudioStream out;
I2SStream out;
BluetoothA2DPSink a2dp_sink(out);

#define BTN_A_PIN 36
#define AMP_PIN 14

int cur_pos = 0;
int volumeChangedTime = 0;

void setup()
{
     // Serial.begin(115200);
     pinMode(AMP_PIN, OUTPUT);
     pinMode(BTN_A_PIN, INPUT);

     digitalWrite(AMP_PIN, HIGH);

     I2SConfig cfg = out.defaultConfig(TX_MODE);
     cfg.pin_bck = 26;  // BCK
     cfg.pin_ws = 4;    // LRCK (WS)
     cfg.pin_data = 25; // DATA
     out.begin(cfg);

     a2dp_sink.start("ESP32MUSIC");

     xTaskCreate(evb_touch_init, "touch init", 1024 * 8, NULL, 3, NULL);
}

void loop()
{

}
void onTouchSlidePos(int pos)
{
     if (pos == 0xFF)
          return;

     // 将pos限制在0~100范围，并四舍五入到最近的5的倍数
     pos = constrain(pos, 0, 100);
     pos = (pos + 2) / 5 * 5; // 四舍五入到最接近的5的倍数

     // 强制将大于等于90的pos设为100，小于等于10设为0（可选）
     if (pos >= 90)
          pos = 100;
     if (pos <= 10)
          pos = 0;

     // 如果新的pos和旧的cur_pos不同，且时间间隔满足，则设置音量,delay 15us避免频繁调用
     if (pos != cur_pos && (millis() - volumeChangedTime > 15))
     {
          int volume = pos * 127 / 100; // 映射到 0~127
          a2dp_sink.set_volume(volume);
          volumeChangedTime = millis();
          cur_pos = pos;
          // Serial.printf("滑条位置:%d => 设置音量: %d\n", pos, volume);
     }
}