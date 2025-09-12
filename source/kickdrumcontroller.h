#pragma once

#include "public.sdk/source/vst/vsteditcontroller.h"
#include "kickdrumcids.h"

namespace Steinberg {
namespace Vst {

class KickDrumController : public EditController
{
public:
        KickDrumController() = default;
        ~KickDrumController() SMTG_OVERRIDE = default;

        static FUnknown* createInstance(void* /*context*/)
        {
                return (IEditController*)new KickDrumController;
        }

        tresult PLUGIN_API initialize(FUnknown* context) SMTG_OVERRIDE;
        tresult PLUGIN_API terminate() SMTG_OVERRIDE;
        tresult PLUGIN_API setComponentState(IBStream* state) SMTG_OVERRIDE;
};

}}