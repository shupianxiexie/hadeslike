#include "Skill.h"
#include "Character.h"

Skill::Skill(std::string name, int dmg)
    : m_name(std::move(name)), m_damage(dmg)
{}

NormalSlash::NormalSlash()
    : Skill("Normal Slash", PLAYER_ATK_DMG)
{}

void NormalSlash::use(Character&, Character& target) {
    target.takeDamage(m_damage);
}
HeavySlash::HeavySlash()
    : Skill("Heavy Slash", BOSS_HEAVY_DMG)
{}

void HeavySlash::use(Character&, Character& target) {
    target.takeDamage(m_damage);
}
