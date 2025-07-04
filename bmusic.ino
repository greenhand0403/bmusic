#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

AnalogAudioStream out;
BluetoothA2DPSink a2dp_sink(out);
bool closeAMP = true;
#define BTN_A_PIN 36
#define AMP_PIN 14
static int lastVol = -1;
float gain = 0.1;
void my_audio_callback(const uint8_t *data, uint32_t len)
{
     // 输入是 int16_t PCM 数据（立体声）
     static int16_t buffer[512];
     int samples = len / sizeof(int16_t);
     if (samples > 512)
          samples = 512;

     const int16_t *pcm = (const int16_t *)data;
     for (int i = 0; i < samples; i++)
     {
          // buffer[i] = (int16_t)(pcm[i] * 0.2);
          int16_t raw = pcm[i];
          float scaled = raw * 0.3;

          if (abs(raw) < 300)
          {
               // 低音量+弱信号，认为是背景噪声 -> 压制
               scaled *= 0.1f;
          }

          // clip 防止溢出
          if (scaled > 32767)
               scaled = 32767;
          if (scaled < -32768)
               scaled = -32768;

          buffer[i] = (int16_t)scaled;
     }

     // 交给 AnalogAudioStream 播放
     out.write((uint8_t *)buffer, samples * sizeof(int16_t));
}
// 自定义音量控制类
class MyVolumeControl : public A2DPVolumeControl
{
protected:
     void set_volume(uint8_t volume) override
     {
          // 映射 0~127 -> 0~4096（volumeFactor）
          // 可用 pow(), log(), 或简单线性映射
          float mapped = pow((float)volume / 127.0f, 1.5); // 更柔和的低音缩放
          volumeFactor = mapped * volumeFactorMax;

          Serial.printf("Volume %d -> factor %d\n", volume, volumeFactor);
     }
};

MyVolumeControl myVolume;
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

     a2dp_sink.set_stream_reader(my_audio_callback);
     
     // a2dp_sink.set_volume_control(&myVolume);
}

void loop()
{
     // 程序禁用功放 DAC输出噪声固定范围固定固定，没有 DAC 参考电压
     esp_a2d_audio_state_t stat = a2dp_sink.get_audio_state();
     float volume = a2dp_sink.get_volume();
     if (stat == esp_a2d_audio_state_t::ESP_A2D_AUDIO_STATE_STARTED)
     {
          if (closeAMP && volume > 16)
          {
               digitalWrite(AMP_PIN, LOW);
               closeAMP = false;
          }
          else if (!closeAMP && volume <= 12)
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
