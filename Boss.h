#pragma once
#include "Character.h"
#include "Skill.h"
#include <random>

class Player;

class Boss final : public Character {
public:
    Boss(int x, int y, Player& player);
    void update() override;
    void draw() const override;
    void attack(Character& target) override;

    BossState state()    const { return m_state; }
    bool isInWindup()    const { return m_state == BossState::ATTACK_WINDUP; }
    bool isAttacking()   const { return m_state == BossState::ATTACK_ACTIVE; }
    bool isHeavyWarning() const { return m_state == BossState::HEAVY_WARNING; }

    void onPerfectDeflected();

private:
    Player&   m_playerRef;
    BossState m_state;
    NormalSlash m_normalSkill;
    HeavySlash  m_heavySkill;
    int m_aiTick, m_windupTimer, m_cooldownTimer, m_warningTimer;
    std::mt19937 m_rng;

    void enterState(BossState s);
    int  randomInt(int min, int max);
};
