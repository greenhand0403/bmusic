#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

AnalogAudioStream out;
BluetoothA2DPSink a2dp_sink(out);
bool closeAMP = true;
#define BTN_A_PIN 36
#define AMP_PIN 14
static int lastVol = -1;
float gain_mapping(int bt_vol)
{
     float v = bt_vol / 127.0f;

     // 加一个非线性（对数）放大低音量
     // float mapped = 0.2 + 0.8 * pow(v, 1.5); // 保底0.2，映射更自然
     float mapped = log10(1 + 9 * v) / log10(10);
     return min(mapped, 1.0f);
}

void vcb(int vol)
{
     // vol 范围通常是 0~127，根据 AVRCP 标准
     float gain = a2dp_sink.get_volume();
     float adj_vol = 127 * gain_mapping(gain);
     a2dp_sink.set_volume(gain);
}
void setup()
{
     Serial.begin(115200);
     pinMode(AMP_PIN, OUTPUT);
     pinMode(BTN_A_PIN, INPUT);
     digitalWrite(AMP_PIN, HIGH);
     digitalWrite(25, 0);
     digitalWrite(26, 0);
     a2dp_sink.get_audio_state();
     a2dp_sink.start("ESP32MUSIC32");
     // a2dp_sink.set_avrc_rn_volumechange_completed(vcb);
}

void loop()
{
     // 程序禁用功放
     esp_a2d_audio_state_t stat = a2dp_sink.get_audio_state();
     float gain = a2dp_sink.get_volume();
     if (stat == esp_a2d_audio_state_t::ESP_A2D_AUDIO_STATE_STARTED)
     {
          if (closeAMP && gain > 25)
          {
               digitalWrite(AMP_PIN, LOW);
               closeAMP = false;
          }
          else if (!closeAMP && gain <= 25)
          {
               digitalWrite(AMP_PIN, HIGH);
               digitalWrite(25, 0);
               digitalWrite(26, 0);
               closeAMP = true;
          }
     }
     else
     {
          if (!closeAMP)
          {
               digitalWrite(AMP_PIN, HIGH);
               digitalWrite(25, 0);
               digitalWrite(26, 0);
               closeAMP = true;
          }
     }
     delay(200);
}
