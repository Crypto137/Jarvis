#include "Hooks/Implementations/BugFixes.h"

namespace Jarvis::BugFixes
{

void __fastcall Scaleform_GFx_Loader_Destructor(Scaleform::GFx::Loader* loader)
{
    // IME manager doesn't get properly cleaned up in 1.48, resulting in the game crashing on exit.
    // This hook backports Gazillion's fix from 1.52+.

    auto setState = static_cast<Scaleform::GFx::StateBag::SetStateFn>(loader->__vftable[2]);
    setState(loader, Scaleform::GFx::State::State_IMEManager, nullptr);

    g_Scaleform_GFx_Loader_DestructorOriginal(loader);
}

}
