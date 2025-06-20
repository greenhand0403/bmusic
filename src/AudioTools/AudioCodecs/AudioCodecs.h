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
#include "CodecWAV.h"
#include "CodecCopy.h"
#include "CodecL8.h"
#include "CodecFloat.h"
#include "CodecBase64.h"
#include "DecoderFromStreaming.h"
#include "MultiDecoder.h"
#include "CodecMTS.h"
#include "CodecADTS.h"
