#pragma once
#include "../Include/PCH.h"
#include "../Include/EventRegistry.h"
#include "Include/PapyrusNames.h"

namespace OnFoodConsumed {
    void Register(RE::BSScript::IVirtualMachine* a_vm);
    void RegisterEvents();
}