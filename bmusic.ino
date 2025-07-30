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
// VolumeStream volumeControl(out);  // 包装音量控制层
BluetoothA2DPSink a2dp_sink(out);
bool closeAMP = true;
#define BTN_A_PIN 36
#define AMP_PIN 14

void enableAMP(bool open)
{
     if (open)
     {
          digitalWrite(AMP_PIN, LOW);
          closeAMP = false;
     }
     else
     {
          digitalWrite(AMP_PIN, HIGH);
          // digitalWrite(25, 0);
          // digitalWrite(26, 0);
          closeAMP = true;
     }
     delay(100);
}

void lowVolumeMute()
{
     esp_a2d_audio_state_t stat = a2dp_sink.get_audio_state();
     float volume = a2dp_sink.get_volume();
     if (stat == esp_a2d_audio_state_t::ESP_A2D_AUDIO_STATE_STARTED)
     {
          if (closeAMP && volume > 12)
          {
               enableAMP(true);
          }
          else if (!closeAMP && volume <= 10)
          {
               enableAMP(false);
          }
     }
     else
     {
          if (!closeAMP)
          {
               enableAMP(false);
          }
     }
}
int cur_pos = 0;
volatile bool volumeChanged = false;
int volumeChangedTime = 0;
void setup()
{
     // Serial.begin(115200);
     pinMode(AMP_PIN, OUTPUT);
     pinMode(BTN_A_PIN, INPUT);

     enableAMP(false);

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
     // lowVolumeMute();
     // if (volumeChanged && millis() - volumeChangedTime > 500)
     // {
     //      volumeChanged = false;
     //      volumeChangedTime = millis();
     // }
}
void onTouchSlidePos(int pos)
{
     if (pos == 0xFF)
          return;

     if (pos >= 90)
          pos = 100;
     if (pos <= 10)
          pos = 0;
     
     if (abs(pos - cur_pos) > 3)
     {
          if ((volumeChanged == false) && millis() - volumeChangedTime > 500)
          {
               volumeChanged = true;
          }
     }
     cur_pos = pos;
}