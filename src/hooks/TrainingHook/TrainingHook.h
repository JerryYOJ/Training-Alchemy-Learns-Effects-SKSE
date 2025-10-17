#pragma once

class TrainingHook : HookTemplate<TrainingHook> {
public:
	static void Install();
	static void InstallLate();

protected:
	static void IncrementSkill(RE::PlayerCharacter* player, RE::ActorValue skill, bool unk);
private:

	inline static REL::Relocation<decltype(IncrementSkill)> _IncrementSkill;
};