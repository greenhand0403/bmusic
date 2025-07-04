#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

AnalogAudioStream out;
BluetoothA2DPSink a2dp_sink(out);
bool closeAMP = true;
#define BTN_A_PIN 36
#define AMP_PIN 14
static int lastVol = -1;
#define NOISE_CALIBRATION_FRAMES 200
#define NOISE_THRESHOLD 100 // 调整此值决定“多小算噪声”
#define GAIN 0.3f           // 你设置的音量系数

// 静音噪声模型（由平均帧噪声构成）
static int16_t noise_profile[512] = {0};
static bool noise_profile_ready = false;
static int noise_profile_frames = 0;

void my_audio_callback(const uint8_t *data, uint32_t len)
{
     static int16_t buffer[512];
     int samples = len / sizeof(int16_t);
     if (samples > 512)
          samples = 512;

     const int16_t *pcm = (const int16_t *)data;

     // === Step 1: 噪声建模 ===
     if (!noise_profile_ready)
     {
          for (int i = 0; i < samples; i++)
          {
               noise_profile[i] += pcm[i] / NOISE_CALIBRATION_FRAMES;
          }
          noise_profile_frames++;
          if (noise_profile_frames >= NOISE_CALIBRATION_FRAMES)
          {
               noise_profile_ready = true;
               Serial.println("噪声模型采集完毕");
          }
          memset(buffer, 0, samples * sizeof(int16_t));
          out.write((uint8_t *)buffer, samples * sizeof(int16_t));
          return;
     }

     // === Step 2: 实时降噪 + 门限静音 ===
     int sum = 0;
     float prev = 0;
     for (int i = 0; i < samples; i++)
     {
          // int16_t sample = pcm[i] - noise_profile[i]; // 减去背景噪声
          int16_t sample = 0.2*pcm[i] + 0.8*prev; // 减去背景噪声
          sample = (int16_t)(sample * GAIN);          // 音量调整

          // 门限静音：小于一定值直接归 0
          if (abs(sample) < NOISE_THRESHOLD)
               sample = 0;

          buffer[i] = sample;
          prev = sample;
          sum += abs(sample);
     }

     // === Step 3: 动态“完全静音”判断 ===
     float avg = sum / (float)samples;
     if (avg < 25.0f)
     {
          memset(buffer, 0, samples * sizeof(int16_t)); // 完全静音
     }

     // 播放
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
