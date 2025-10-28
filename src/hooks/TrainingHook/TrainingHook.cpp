#include "TrainingHook.h"

#include "../../configmanager.h"

#include "MinHook.h"
#undef GetObject

void TrainingHook::Install() {
    REL::Relocation<std::uintptr_t> hookPoint{ RELOCATION_ID(51793, 52667), REL::VariantOffset(0xCE, 0xD8, 0) };
    _IncrementSkill = SKSE::GetTrampoline().write_call<5>(hookPoint.address(), IncrementSkill);

    srand(time(0));
}

void TrainingHook::InstallLate() {
    auto&& cfg = ConfigManager::getInstance();

    cfg.HasKey("ItemRolls", "2");
    cfg.HasKey("EffectRolls", "1");
}

void TrainingHook::IncrementSkill(RE::PlayerCharacter* player, RE::ActorValue skill, bool unk)
{
    if (skill == RE::ActorValue::kAlchemy) {
        std::vector<RE::IngredientItem*> ingredients;
        auto&& inv = player->GetInventoryChanges();
        for (auto&& it : *inv->entryList) {
            if (it->GetObject()->Is(RE::IngredientItem::FORMTYPE)) ingredients.push_back(it->GetObject()->As<RE::IngredientItem>());
        }

        static auto&& cfg = ConfigManager::getInstance();

        int size = ingredients.size();

        if(size == 0) return _IncrementSkill(player, skill, unk);

        int itemroll = 2;
        int effroll = 1;
        try {
            itemroll = std::stoi(cfg.GetKey("ItemRolls"));
            effroll = std::stoi(cfg.GetKey("EffectRolls"));
        }
        catch (std::exception& e) {
            logger::error("{}", e.what());
        }
        

        for (int i = 0; i < itemroll; i++) {
            int idx = rand() % size;

            auto&& ing = ingredients[idx];

            for (int j = 0; j < effroll; j++) {
                if (ing->gamedata.knownEffectFlags >= 0xF) break;

                int eff = 0;
                while (ing->gamedata.knownEffectFlags & (1 << eff)) eff = rand() % 4;

                static REL::Relocation<void(RE::IngredientItem* ingredient, uint8_t whichEffect)> LearnEffect{ RELOCATION_ID(11117, 11229) };
                static REL::Relocation<void(const char* a_notification, const char* a_soundToPlay, bool a_cancelIfAlreadyQueued)> ShowHUDMessage{RELOCATION_ID(52050, 52933)};
                
                LearnEffect(ing, eff);
                ShowHUDMessage(std::format("{} discovered from {}", ing->effects[eff]->baseEffect->GetName(), ing->GetName()).c_str(), "UIAlchemyLearnEffect", 1);
            }
        }

    }

    return _IncrementSkill(player, skill, unk);
}



