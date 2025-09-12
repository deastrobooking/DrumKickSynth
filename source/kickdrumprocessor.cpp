#include "kickdrumprocessor.h"
#include "kickdrumcids.h"

#include "pluginterfaces/base/ftypes.h"
#include "pluginterfaces/base/funknown.h"
#include "base/source/fstreamer.h"
#include "pluginterfaces/vst/ivstparameterchanges.h"
#include "pluginterfaces/vst/ivstevents.h"

#include <algorithm>
#include <cmath>

namespace Steinberg {
namespace Vst {

KickDrumProcessor::KickDrumProcessor()
: fVolume(1.0f)
, fFrequency(60.0f)
, fDecay(0.5f)
, fPunch(0.3f)
, mSampleRate(44100.0)
, mPhase(0.0f)
, mEnvelope(0.0f)
, mNoteTriggered(false)
{
        setControllerClass(kKickDrumControllerUID);
}

tresult PLUGIN_API KickDrumProcessor::initialize(FUnknown* context)
{
        tresult result = AudioEffect::initialize(context);
        if (result != kResultOk)
        {
                return result;
        }

        addAudioOutput(STR16("Stereo Out"), SpeakerArr::kStereo);
        addEventInput(STR16("Event In"), 1);

        return kResultOk;
}

tresult PLUGIN_API KickDrumProcessor::terminate()
{
        return AudioEffect::terminate();
}

tresult PLUGIN_API KickDrumProcessor::setActive(TBool state)
{
        if (state)
                mSampleRate = processSetup.sampleRate;
        return AudioEffect::setActive(state);
}

tresult PLUGIN_API KickDrumProcessor::process(ProcessData& data)
{
        // Process parameter changes
        if (data.inputParameterChanges)
        {
                int32 numParamsChanged = data.inputParameterChanges->getParameterCount();
                for (int32 index = 0; index < numParamsChanged; index++)
                {
                        IParamValueQueue* paramQueue = data.inputParameterChanges->getParameterData(index);
                        if (paramQueue)
                        {
                                ParamValue value;
                                int32 sampleOffset;
                                int32 numPoints = paramQueue->getPointCount();
                                
                                if (paramQueue->getPoint(numPoints - 1, sampleOffset, value) == kResultTrue)
                                {
                                        switch (paramQueue->getParameterId())
                                        {
                                        case kParamVolume:
                                                fVolume = (float)value;
                                                break;
                                        case kParamFrequency:
                                                fFrequency = 30.0f + (float)value * 120.0f; // 30-150 Hz range
                                                break;
                                        case kParamDecay:
                                                fDecay = 0.1f + (float)value * 2.0f; // 0.1-2.1 seconds
                                                break;
                                        case kParamPunch:
                                                fPunch = (float)value;
                                                break;
                                        }
                                }
                        }
                }
        }

        // Process events (MIDI)
        if (data.inputEvents)
        {
                int32 numEvents = data.inputEvents->getEventCount();
                for (int32 index = 0; index < numEvents; index++)
                {
                        Event event;
                        if (data.inputEvents->getEvent(index, event) == kResultOk)
                        {
                                if (event.type == Event::kNoteOnEvent)
                                {
                                        triggerNote();
                                }
                        }
                }
        }

        // Process audio
        if (data.numOutputs == 0 || data.numSamples == 0)
                return kResultOk;

        float* outputL = data.outputs[0].channelBuffers32[0];
        float* outputR = data.outputs[0].channelBuffers32[1];

        if (outputL && outputR)
        {
                generateKickDrum(outputL, outputR, data.numSamples);
        }

        return kResultOk;
}

void KickDrumProcessor::generateKickDrum(float* outputL, float* outputR, int32 numSamples)
{
        for (int32 i = 0; i < numSamples; i++)
        {
                float sample = 0.0f;
                
                if (mEnvelope > 0.001f)
                {
                        // Generate kick drum waveform
                        float frequency = fFrequency * (1.0f + fPunch * mEnvelope);
                        float sine = std::sin(mPhase);
                        
                        // Add some click/punch at the beginning
                        float click = mEnvelope > 0.8f ? std::sin(mPhase * 8.0f) * 0.3f : 0.0f;
                        
                        sample = (sine + click) * mEnvelope * fVolume;
                        
                        // Update phase
                        mPhase += (float)(2.0 * M_PI * frequency / mSampleRate);
                        if (mPhase > 2.0 * M_PI)
                                mPhase -= (float)(2.0 * M_PI);
                        
                        // Decay envelope
                        mEnvelope *= (float)std::pow(0.001, 1.0 / (fDecay * mSampleRate));
                }
                
                outputL[i] = sample;
                outputR[i] = sample;
        }
}

void KickDrumProcessor::triggerNote()
{
        mEnvelope = 1.0f;
        mPhase = 0.0f;
        mNoteTriggered = true;
}

tresult PLUGIN_API KickDrumProcessor::setState(IBStream* state)
{
        IBStreamer streamer(state, kLittleEndian);
        
        float savedVolume = 1.0f;
        float savedFrequency = 60.0f;
        float savedDecay = 0.5f;
        float savedPunch = 0.3f;
        
        if (streamer.readFloat(savedVolume) == false) return kResultFalse;
        if (streamer.readFloat(savedFrequency) == false) return kResultFalse;
        if (streamer.readFloat(savedDecay) == false) return kResultFalse;
        if (streamer.readFloat(savedPunch) == false) return kResultFalse;
        
        fVolume = savedVolume;
        fFrequency = savedFrequency;
        fDecay = savedDecay;
        fPunch = savedPunch;
        
        return kResultOk;
}

tresult PLUGIN_API KickDrumProcessor::getState(IBStream* state)
{
        IBStreamer streamer(state, kLittleEndian);
        
        streamer.writeFloat(fVolume);
        streamer.writeFloat(fFrequency);
        streamer.writeFloat(fDecay);
        streamer.writeFloat(fPunch);
        
        return kResultOk;
}

}}