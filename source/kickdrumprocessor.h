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

protected:
        // Kick drum synthesis parameters
        float fVolume;
        float fFrequency;
        float fDecay;
        float fPunch;
        
        // Synthesis state
        double mSampleRate;
        float mPhase;
        float mEnvelope;
        bool mNoteTriggered;
        
        void generateKickDrum(float* outputL, float* outputR, int32 numSamples);
        void triggerNote();
};

}}
