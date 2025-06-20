#pragma once
#include "src/AudioToolsConfig.h"
#if defined(USE_IDF_LOGGER)
#include "src/AudioTools/CoreAudio/AudioLoggerIDF.h"
#else
#include "src/AudioTools/CoreAudio/AudioLoggerSTD.h"
#endif