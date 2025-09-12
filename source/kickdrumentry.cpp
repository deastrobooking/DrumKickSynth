#include "version.h"
#include "kickdrumcids.h"
#include "kickdrumprocessor.h"
#include "kickdrumcontroller.h"

#include "public.sdk/source/main/pluginfactory.h"

#define stringPluginName "KickDrumSynth"

using namespace Steinberg::Vst;

BEGIN_FACTORY_DEF ("KickDrum Synth", 
                                   "https://www.kickdrumsynth.com", 
                                   "mailto:info@kickdrumsynth.com")

        DEF_CLASS2 (INLINE_UID_FROM_FUID(kKickDrumProcessorUID),
                                PClassInfo::kManyInstances,
                                kVstAudioEffectClass,
                                stringPluginName,
                                Vst::kDistributable,
                                Vst::PlugType::kInstrumentSynth,
                                FULL_VERSION_STR,
                                kVstVersionString,
                                KickDrumProcessor::createInstance)

        DEF_CLASS2 (INLINE_UID_FROM_FUID(kKickDrumControllerUID),
                                PClassInfo::kManyInstances,
                                kVstComponentControllerClass,
                                stringPluginName "Controller",
                                0,
                                "",
                                FULL_VERSION_STR,
                                kVstVersionString,
                                KickDrumController::createInstance)

END_FACTORY