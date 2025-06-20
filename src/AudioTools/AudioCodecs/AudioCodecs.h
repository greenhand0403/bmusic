#pragma once

/**
 * @defgroup codecs Codecs
 * @ingroup main
 * @brief Audio Coder and Decoder
 **/

/**
 * @defgroup encoder Encoder
 * @ingroup codecs
 * @brief Audio Encoder
 **/

/**
 * @defgroup decoder Decoder
 * @ingroup codecs
 * @brief Audio Decoder
 **/

// codecs that do not require any additional library
#include "src/AudioTools/AudioCodecs/CodecWAV.h"
#include "src/AudioTools/AudioCodecs/CodecCopy.h"
#include "src/AudioTools/AudioCodecs/CodecL8.h"
#include "src/AudioTools/AudioCodecs/CodecFloat.h"
#include "src/AudioTools/AudioCodecs/CodecBase64.h"
#include "src/AudioTools/AudioCodecs/DecoderFromStreaming.h"
#include "src/AudioTools/AudioCodecs/MultiDecoder.h"
#include "src/AudioTools/AudioCodecs/CodecMTS.h"
#include "src/AudioTools/AudioCodecs/CodecADTS.h"
