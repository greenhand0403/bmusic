#pragma once
#include "../../AudioToolsConfig.h"
#if defined(USE_IDF_LOGGER)
#include "../CoreAudio/AudioLoggerIDF.h"
#else
#include "../CoreAudio/AudioLoggerSTD.h"
#endif