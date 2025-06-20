#include "src/AudioTools.h"
#include "src/BluetoothA2DPSink.h"

AnalogAudioStream out;
BluetoothA2DPSink a2dp_sink(out);

void setup()
{
     a2dp_sink.start("ESP32BLE--DAC");
}

void loop()
{
}
