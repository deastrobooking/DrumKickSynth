#pragma once

#include "pluginterfaces/base/funknown.h"
#include "pluginterfaces/vst/vsttypes.h"

static const Steinberg::FUID kKickDrumProcessorUID (0x12345678, 0x12345678, 0x12345678, 0x12345678);
static const Steinberg::FUID kKickDrumControllerUID (0x87654321, 0x87654321, 0x87654321, 0x87654321);

#define KickDrumVST3Category "Instrument"

enum KickDrumParams : Steinberg::Vst::ParamID
{
	kParamVolume = 0,
	kParamFrequency,
	kParamDecay,
	kParamPunch,
	kNumParams
};