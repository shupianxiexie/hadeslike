#pragma once
#include "Resource.h"
#include <string>
#include <vector>
#include <random>
#include <array>

struct Boon {
    std::string name;
    std::string description;
    BoonGod god;
    BoonRarity rarity;
    BoonEffectType effect;
    int value;          // 效果数值
    float percentValue; // 百分比效果（如暴击率）

    Boon() : god(BoonGod::ZEUS), rarity(BoonRarity::COMMON),
             effect(BoonEffectType::ATTACK_DMG_UP), value(0), percentValue(0.0f) {}
    Boon(const char* n, const char* d, BoonGod g, BoonRarity r, BoonEffectType e, int v, float p)
        : name(n), description(d), god(g), rarity(r), effect(e), value(v), percentValue(p) {}
};

class BoonSystem {
private:
    std::mt19937 m_rng;
    std::vector<Boon> m_activeBoons;

    static const std::array<Boon, 24>& getPool();

public:
    BoonSystem();

    std::array<Boon, 3> generateChoices();

    void addBoon(const Boon& b);

    const std::vector<Boon>& activeBoons() const { return m_activeBoons; }

    int  totalAttackBonus() const;
    int  totalHpBonus() const;
    float critChance() const;
    int  chainDamage() const;
    int  poisonDamage() const;
    int  knockbackDist() const;
    float damageReduction() const;
    int  healOnKill() const;
    int  extraDashCount() const;
    int  speedBonus() const;
    int  dashDamage() const;

    void clear();
};
