#include <MinHook.h>

#include "TrainingHook/TrainingHook.h"

namespace Hooks {
    void Install() { 
        MH_Initialize();

        TrainingHook::Install();

        MH_EnableHook(MH_ALL_HOOKS);
        return;
    }

    void InstallLate() {

        TrainingHook::InstallLate();

    }
}