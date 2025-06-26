// #include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

// AnalogAudioStream out;
// BluetoothA2DPSink a2dp_sink(out);
#include "driver/i2s.h"
#include "driver/dac.h" // 如果你使用内置 DAC

BluetoothA2DPSink a2dp_sink;

// 使用内部 DAC（GPIO 25 / 26），配置 I2S
void setup_i2s_for_dac()
{
     const i2s_config_t i2s_config = {
         .mode = (i2s_mode_t)(I2S_MODE_MASTER | I2S_MODE_TX | I2S_MODE_DAC_BUILT_IN),
         .sample_rate = 44100,
         .bits_per_sample = I2S_BITS_PER_SAMPLE_16BIT,
         .channel_format = I2S_CHANNEL_FMT_RIGHT_LEFT, // 双通道输出到 GPIO25 和 GPIO26
         .communication_format = I2S_COMM_FORMAT_I2S_MSB,
         .intr_alloc_flags = 0,
         .dma_buf_count = 8,
         .dma_buf_len = 128,
         .use_apll = false,
         .tx_desc_auto_clear = true,
         .fixed_mclk = 0};

     i2s_driver_install(I2S_NUM_0, &i2s_config, 0, NULL);
     i2s_set_dac_mode(I2S_DAC_CHANNEL_LEFT_EN); // DAC1=GPIO25 左声道，DAC2=GPIO26 右声道
}

// 蓝牙接收数据回调，把音频数据直接写入 I2S/DAC
void audio_data_callback(const uint8_t *data, uint32_t len)
{
     size_t written;
     i2s_write(I2S_NUM_0, data, len, &written, 150);
}

void setup()
{
     setup_i2s_for_dac();
     a2dp_sink.set_stream_reader(audio_data_callback);
     a2dp_sink.set_auto_reconnect(true);
     a2dp_sink.start("ESP32000DAC");
}

void loop()
{
}
