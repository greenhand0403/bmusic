#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

// AnalogAudioStream out;
I2SStream out;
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
}

void lowVolumeMute()
{
     esp_a2d_audio_state_t stat = a2dp_sink.get_audio_state();
     float volume = a2dp_sink.get_volume();
     if (stat == esp_a2d_audio_state_t::ESP_A2D_AUDIO_STATE_STARTED)
     {
          if (closeAMP && volume > 22)
          {
               enableAMP(true);
          }
          else if (!closeAMP && volume <= 20)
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

void setup()
{
     pinMode(AMP_PIN, OUTPUT);
     pinMode(BTN_A_PIN, INPUT);

     enableAMP(false);

     I2SConfig cfg = out.defaultConfig(TX_MODE);
     cfg.pin_bck = 26;  // BCK
     cfg.pin_ws = 4;   // LRCK (WS)
     cfg.pin_data = 25; // DATA
     out.begin(cfg);

     a2dp_sink.start("ESP32MUSIC");
}

void loop()
{
     // lowVolumeMute();
}
