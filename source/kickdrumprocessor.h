#pragma once

#include "pluginterfaces/base/ftypes.h"
#include "pluginterfaces/base/funknown.h"
#include "public.sdk/source/vst/vstaudioeffect.h"
#include "kickdrumcids.h"

namespace Steinberg {
namespace Vst {

class KickDrumProcessor : public AudioEffect
{
public:
        KickDrumProcessor ();
        static FUnknown* createInstance (void* /*context*/) 
        { 
                return (IAudioProcessor*)new KickDrumProcessor; 
        }

        tresult PLUGIN_API initialize (FUnknown* context) SMTG_OVERRIDE;
        tresult PLUGIN_API terminate () SMTG_OVERRIDE;

        tresult PLUGIN_API setActive (TBool state) SMTG_OVERRIDE;
        tresult PLUGIN_API process (ProcessData& data) SMTG_OVERRIDE;
        tresult PLUGIN_API setState (IBStream* state) SMTG_OVERRIDE;
        tresult PLUGIN_API getState (IBStream* state) SMTG_OVERRIDE;

        OVERRIDE_REFCOUNT (AudioEffect)

private:
        // Kick drum synthesis parameters
        float fVolume = 1.0f;
        float fFrequency = 60.0f;
        float fDecay = 0.5f;
        float fPunch = 0.3f;
        
        // Synthesis state
        double mSampleRate = 44100.0;
        float mPhase = 0.0f;
        float mEnvelope = 0.0f;
        bool mNoteTriggered = false;
        
        void generateKickDrum(float* outputL, float* outputR, int32 numSamples);
        void triggerNote();
};

}}
