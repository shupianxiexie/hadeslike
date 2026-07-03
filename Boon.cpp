#include "Boon.h"
#include <algorithm>
#include <chrono>
#include <unordered_set>
#include <unordered_set>

BoonSystem::BoonSystem()
    : m_rng(static_cast<unsigned>(
          std::chrono::steady_clock::now().time_since_epoch().count()))
{}

const std::array<Boon, 24>& BoonSystem::getPool() {
    static const std::array<Boon, 24> pool = []() {
        std::array<Boon, 24> p{};

        //Zeus: 闪电链
        p[0]  = {"Lightning Strike", "Attack hits chain to nearby foes",
                 BoonGod::ZEUS, BoonRarity::COMMON, BoonEffectType::ATTACK_CHAIN, 8, 0.0f};
        p[1]  = {"Storm''s Fury", "Chain damage greatly increased",
                 BoonGod::ZEUS, BoonRarity::RARE, BoonEffectType::ATTACK_CHAIN, 16, 0.0f};
        p[2]  = {"Double Strike", "Chain bounces an additional time",
                 BoonGod::ZEUS, BoonRarity::EPIC, BoonEffectType::ATTACK_CHAIN, 24, 0.0f};

        // Poseidon: 击退
        p[3]  = {"Tempest Strike", "Attack knocks foes back",
                 BoonGod::POSEIDON, BoonRarity::COMMON, BoonEffectType::ATTACK_KNOCKBACK, 3, 0.0f};
        p[4]  = {"Typhoon''s Fury", "Stronger knockback + damage",
                 BoonGod::POSEIDON, BoonRarity::RARE, BoonEffectType::ATTACK_KNOCKBACK, 6, 0.0f};
        p[5]  = {"Breaking Wave", "Knockback into walls deals extra",
                 BoonGod::POSEIDON, BoonRarity::EPIC, BoonEffectType::ATTACK_KNOCKBACK, 10, 0.0f};

        // Athena: 偏转
        p[6]  = {"Divine Strike", "Attack deflects projectiles",
                 BoonGod::ATHENA, BoonRarity::COMMON, BoonEffectType::DEFENSE_DMG_REDUCTION, 0, 0.15f};
        p[7]  = {"Bronze Skin", "Greatly reduce incoming damage",
                 BoonGod::ATHENA, BoonRarity::RARE, BoonEffectType::DEFENSE_DMG_REDUCTION, 0, 0.25f};
        p[8]  = {"Holy Shield", "Massive damage reduction",
                 BoonGod::ATHENA, BoonRarity::EPIC, BoonEffectType::DEFENSE_DMG_REDUCTION, 0, 0.35f};

        //Ares: 直伤加成
        p[9]  = {"Curse of Agony", "Attack damage increased",
                 BoonGod::ARES, BoonRarity::COMMON, BoonEffectType::ATTACK_DMG_UP, 5, 0.0f};
        p[10] = {"Blood Frenzy", "Greatly increased attack damage",
                 BoonGod::ARES, BoonRarity::RARE, BoonEffectType::ATTACK_DMG_UP, 10, 0.0f};
        p[11] = {"Battle Rage", "Massive attack damage boost",
                 BoonGod::ARES, BoonRarity::EPIC, BoonEffectType::ATTACK_DMG_UP, 18, 0.0f};

        //Artemis: 暴击
        p[12] = {"Deadly Strike", "Chance to deal critical damage",
                 BoonGod::ARTEMIS, BoonRarity::COMMON, BoonEffectType::ATTACK_CRIT, 0, 0.15f};
        p[13] = {"Hunter''s Mark", "Higher critical hit chance",
                 BoonGod::ARTEMIS, BoonRarity::RARE, BoonEffectType::ATTACK_CRIT, 0, 0.25f};
        p[14] = {"Clean Kill", "Critical hits deal massive damage",
                 BoonGod::ARTEMIS, BoonRarity::EPIC, BoonEffectType::ATTACK_CRIT, 0, 0.35f};

        //Dionysus: 中毒
        p[15] = {"Drunken Strike", "Attack inflicts poison",
                 BoonGod::DIONYSUS, BoonRarity::COMMON, BoonEffectType::ATTACK_POISON, 3, 0.0f};
        p[16] = {"Strong Drink", "Stronger poison damage",
                 BoonGod::DIONYSUS, BoonRarity::RARE, BoonEffectType::ATTACK_POISON, 6, 0.0f};
        p[17] = {"Numbing Sensation", "Potent poison",
                 BoonGod::DIONYSUS, BoonRarity::EPIC, BoonEffectType::ATTACK_POISON, 10, 0.0f};

        //Aphrodite: 生命/治疗
        p[18] = {"Life Affirmation", "Heart containers increased",
                 BoonGod::APHRODITE, BoonRarity::COMMON, BoonEffectType::DEFENSE_HP_UP, 20, 0.0f};
        p[19] = {"Sweet Surrender", "Heal when slaying foes",
                 BoonGod::APHRODITE, BoonRarity::RARE, BoonEffectType::DEFENSE_HEAL_ON_KILL, 8, 0.0f};
        p[20] = {"Unhealthy Fixation", "Great health boost",
                 BoonGod::APHRODITE, BoonRarity::EPIC, BoonEffectType::DEFENSE_HP_UP, 40, 0.0f};

        //Hermes: 速度/闪避
        p[21] = {"Swift Strike", "Gain an extra dash",
                 BoonGod::HERMES, BoonRarity::COMMON, BoonEffectType::UTILITY_DASH_UP, 1, 0.0f};
        p[22] = {"Hyper Sprint", "Dash leaves damaging trail",
                 BoonGod::HERMES, BoonRarity::RARE, BoonEffectType::UTILITY_DASH_DMG, 10, 0.0f};
        p[23] = {"Greatest Reflex", "Move and dash faster",
                 BoonGod::HERMES, BoonRarity::EPIC, BoonEffectType::UTILITY_SPEED_UP, 1, 0.0f};

        return p;
    }();
    return pool;
}

std::array<Boon, 3> BoonSystem::generateChoices() {
    const auto& pool = getPool();
    std::array<Boon, 3> choices{};

    std::uniform_int_distribution<size_t> dist(0, pool.size() - 1);
    int picked = 0;
    std::unordered_set<size_t> used;

    while (picked < 3) {
        size_t idx = dist(m_rng);
        if (used.insert(idx).second) {
            choices[picked] = pool[idx];
            ++picked;
        }
    }

    return choices;
}

void BoonSystem::addBoon(const Boon& b) {
    m_activeBoons.push_back(b);
}

void BoonSystem::clear() {
    m_activeBoons.clear();
}

int BoonSystem::totalAttackBonus() const {
    int sum = 0;
    for (auto& b : m_activeBoons) {
        if (b.effect == BoonEffectType::ATTACK_DMG_UP) sum += b.value;
        if (b.effect == BoonEffectType::ATTACK_KNOCKBACK) sum += b.value;
        if (b.effect == BoonEffectType::UTILITY_DASH_DMG) sum += b.value;
    }
    return sum;
}

int BoonSystem::totalHpBonus() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::DEFENSE_HP_UP) sum += b.value;
    return sum;
}

float BoonSystem::critChance() const {
    float c = 0.0f;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::ATTACK_CRIT) c += b.percentValue;
    return c;
}

int BoonSystem::chainDamage() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::ATTACK_CHAIN) sum += b.value;
    return sum;
}

int BoonSystem::poisonDamage() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::ATTACK_POISON) sum += b.value;
    return sum;
}

int BoonSystem::knockbackDist() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::ATTACK_KNOCKBACK) sum += b.value;
    return sum;
}

float BoonSystem::damageReduction() const {
    float r = 0.0f;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::DEFENSE_DMG_REDUCTION) r += b.percentValue;
    return r;
}

int BoonSystem::healOnKill() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::DEFENSE_HEAL_ON_KILL) sum += b.value;
    return sum;
}

int BoonSystem::extraDashCount() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::UTILITY_DASH_UP) sum += b.value;
    return sum;
}

int BoonSystem::speedBonus() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::UTILITY_SPEED_UP) sum += b.value;
    return sum;
}

int BoonSystem::dashDamage() const {
    int sum = 0;
    for (auto& b : m_activeBoons)
        if (b.effect == BoonEffectType::UTILITY_DASH_DMG) sum += b.value;
    return sum;
}


