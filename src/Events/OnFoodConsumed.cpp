#include "OnFoodConsumed.h"
#include "../Include/EventRegistry.h"
#include "Include/PapyrusNames.h"

namespace OnFoodConsumed {
    namespace {
        Events::EventRegistry<RE::TESForm*> registry{PapyrusNames::kPlayerFoodConsumedEventName, 'SFCD'};

        struct FoodConsumedSink : RE::BSTEventSink<RE::TESEquipEvent> {
            RE::BSEventNotifyControl ProcessEvent(const RE::TESEquipEvent* a_event, RE::BSTEventSource<RE::TESEquipEvent>*) override {
                if (!a_event || !a_event->equipped || !a_event->actor) {
                    return RE::BSEventNotifyControl::kContinue;
                }

                if (auto* ui = RE::UI::GetSingleton(); !ui || ui->IsMenuOpen(RE::MainMenu::MENU_NAME)) {
                    return RE::BSEventNotifyControl::kContinue;
                }

                auto* player = RE::PlayerCharacter::GetSingleton();
                if (!player || !player->Is3DLoaded() || a_event->actor.get() != player) {
                    return RE::BSEventNotifyControl::kContinue;
                }

                auto* form = RE::TESForm::LookupByID(a_event->baseObject);
                if (!form) {
                    return RE::BSEventNotifyControl::kContinue;
                }

                bool isFood = false;
                if (auto* alch = form->As<RE::AlchemyItem>()) {
                    if (alch->IsFood() || alch->HasKeywordString("VendorItemFood") || alch->HasKeywordString("VendorItemFoodRaw")) {
                        isFood = true;
                    }
                } else if (form->Is(RE::FormType::Ingredient)) {
                    isFood = true;
                }

                if (isFood) {
                    const auto formID = form->GetFormID();
                    SKSE::log::info("OnFoodConsumed: Player ate {} ({:08X})", form->GetName(), formID);

                    SKSE::GetTaskInterface()->AddTask([formID]() {
                        auto* p = RE::PlayerCharacter::GetSingleton();
                        auto* f = RE::TESForm::LookupByID(formID);
                        if (p && f) {
                            registry.Send(p, f);
                        }
                    });
                }

                return RE::BSEventNotifyControl::kContinue;
            }



        };

        FoodConsumedSink foodConsumedSink;

        void RegisterNative(RE::StaticFunctionTag*, RE::TESQuest* a_quest) {
            SKSE::log::info("OnFoodConsumed: RegisterNative called for quest {:08X}", a_quest ? a_quest->GetFormID() : 0);
            registry.Register(a_quest, nullptr);
        }

        void UnregisterNative(RE::StaticFunctionTag*, RE::TESQuest* a_quest) {
            registry.Unregister(a_quest, nullptr);
        }

    }

    void Register(RE::BSScript::IVirtualMachine *a_vm) {
        a_vm->RegisterFunction(PapyrusNames::kRegisterFoodConsumedName, PapyrusNames::PapyrusQuestScript, RegisterNative);
        a_vm->RegisterFunction(PapyrusNames::kUnregisterFoodConsumedName, PapyrusNames::PapyrusQuestScript, UnregisterNative);
    }

    void RegisterEvents() {
        if (auto* holder = RE::ScriptEventSourceHolder::GetSingleton()) {
            holder->GetEventSource<RE::TESEquipEvent>()->AddEventSink(&foodConsumedSink);
        }
    }
}
