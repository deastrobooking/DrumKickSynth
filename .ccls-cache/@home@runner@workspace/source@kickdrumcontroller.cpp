#include "kickdrumcontroller.h"
#include "kickdrumcids.h"

#include "pluginterfaces/base/ftypes.h"
#include "base/source/fstreamer.h"

namespace Steinberg {
namespace Vst {

tresult PLUGIN_API KickDrumController::initialize(FUnknown* context)
{
	tresult result = EditController::initialize(context);
	if (result != kResultOk)
		return result;

	// Add parameters
	parameters.addParameter(STR16("Volume"), STR16("%"), 0, 1.0, ParameterInfo::kCanAutomate, kParamVolume, 0, STR16("Volume"));
	parameters.addParameter(STR16("Frequency"), STR16("Hz"), 0, 0.25, ParameterInfo::kCanAutomate, kParamFrequency, 0, STR16("Frequency"));
	parameters.addParameter(STR16("Decay"), STR16("s"), 0, 0.24, ParameterInfo::kCanAutomate, kParamDecay, 0, STR16("Decay"));
	parameters.addParameter(STR16("Punch"), STR16("%"), 0, 0.3, ParameterInfo::kCanAutomate, kParamPunch, 0, STR16("Punch"));

	return result;
}

tresult PLUGIN_API KickDrumController::terminate()
{
	return EditController::terminate();
}

tresult PLUGIN_API KickDrumController::setComponentState(IBStream* state)
{
	if (!state)
		return kResultFalse;

	IBStreamer streamer(state, kLittleEndian);
	
	float savedVolume = 1.0f;
	float savedFrequency = 60.0f;
	float savedDecay = 0.5f;
	float savedPunch = 0.3f;
	
	if (streamer.readFloat(savedVolume) == false) return kResultFalse;
	if (streamer.readFloat(savedFrequency) == false) return kResultFalse;
	if (streamer.readFloat(savedDecay) == false) return kResultFalse;
	if (streamer.readFloat(savedPunch) == false) return kResultFalse;
	
	setParamNormalized(kParamVolume, savedVolume);
	setParamNormalized(kParamFrequency, (savedFrequency - 30.0f) / 120.0f);
	setParamNormalized(kParamDecay, (savedDecay - 0.1f) / 2.0f);
	setParamNormalized(kParamPunch, savedPunch);
	
	return kResultOk;
}

}}