#include "Boss.h"
#include "Player.h"
#include <algorithm>
#include <chrono>

Boss::Boss(int x, int y, Player& player)
    : Character(BOSS_HP, BOSS_MAX_HP, x, y),
      m_playerRef(player), m_state(BossState::IDLE),
      m_normalSkill(), m_heavySkill(),
      m_aiTick(0), m_windupTimer(0), m_cooldownTimer(0),
      m_warningTimer(0),
      m_rng(static_cast<unsigned>(
          std::chrono::steady_clock::now().time_since_epoch().count()))
{}
void Boss::enterState(BossState s) { m_state = s; }
int Boss::randomInt(int min, int max) {
    std::uniform_int_distribution<int> dist(min, max); return dist(m_rng);
}

void Boss::attack(Character& target) {
    if (m_state == BossState::ATTACK_ACTIVE) {
        if (inRange(m_playerRef, BOSS_ATTACK_RANGE))
            m_playerRef.onHitByBoss(BOSS_ATK_DMG, false);
    } else if (m_state == BossState::HEAVY_ACTIVE) {
        if (inRange(m_playerRef, BOSS_ATTACK_RANGE))
            m_playerRef.onHitByBoss(BOSS_HEAVY_DMG, true);
    }
}
void Boss::onPerfectDeflected() {
    takeDamage(10);
    enterState(BossState::COOLDOWN);
    m_cooldownTimer = BOSS_ATTACK_COOLDOWN / FRAME_MS;
}

void Boss::update() {
    if (!isAlive()) return;

    int dist = std::abs(m_x - m_playerRef.x());

    switch (m_state) {
    case BossState::IDLE:
        if (--m_aiTick <= 0) { enterState(BossState::CHASE); m_aiTick = BOSS_AI_TICK_MS / FRAME_MS; }
        break;
    case BossState::CHASE:
        if (dist > BOSS_ATTACK_RANGE) {
            if (m_x < m_playerRef.x()) m_x += BOSS_CHASE_SPEED;
            else if (m_x > m_playerRef.x()) m_x -= BOSS_CHASE_SPEED;
        }
        if (dist <= BOSS_ATTACK_RANGE && --m_aiTick <= 0) {
            int roll = randomInt(1, 100);
            if (roll <= 20) { enterState(BossState::HEAVY_WARNING); m_warningTimer = BOSS_HEAVY_WARNING_MS / FRAME_MS; }
            else if (roll <= 60) { enterState(BossState::ATTACK_WINDUP); m_windupTimer = BOSS_ATTACK_WINDUP_MS / FRAME_MS; }
            else { m_aiTick = BOSS_AI_TICK_MS / FRAME_MS; }
        }
        break;
    case BossState::ATTACK_WINDUP:
        if (--m_windupTimer <= 0) {
            enterState(BossState::ATTACK_ACTIVE); attack(m_playerRef);
            enterState(BossState::COOLDOWN); m_cooldownTimer = BOSS_ATTACK_COOLDOWN / FRAME_MS;
        }
        break;
    case BossState::HEAVY_WARNING:
        if (--m_warningTimer <= 0) {
            enterState(BossState::HEAVY_ACTIVE); attack(m_playerRef);
            enterState(BossState::COOLDOWN); m_cooldownTimer = BOSS_ATTACK_COOLDOWN / FRAME_MS;
        }
        break;
    case BossState::COOLDOWN:
        if (--m_cooldownTimer <= 0) { enterState(BossState::CHASE); m_aiTick = BOSS_AI_TICK_MS / FRAME_MS; }
        break;
    default: break;
    }
}
void Boss::draw() const {}
