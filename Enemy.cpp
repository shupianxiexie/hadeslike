#include "Enemy.h"
#include "Player.h"
#include "Projectile.h"
#include <algorithm>
#include <cmath>

Enemy::Enemy(int hp, int maxHp, int x, int y, int damage, int speed, Player* player)
    : Character(hp, maxHp, x, y),
      m_player(player),
      m_damage(damage), m_speed(speed),
      m_state(EnemyState::IDLE),
      m_aiTick(0), m_windupTimer(0), m_cooldownTimer(0),
      m_rng(static_cast<unsigned>(
          std::chrono::steady_clock::now().time_since_epoch().count() ^
          static_cast<uintptr_t>(reinterpret_cast<uintptr_t>(this))))
{}

void Enemy::enterState(EnemyState s) { m_state = s; }

bool Enemy::isAlive() const {
    return m_state != EnemyState::DEAD && m_hp > 0;
}

void Enemy::onHit(int dmg) {
    if (m_state == EnemyState::DEAD) return;
    takeDamage(dmg);
    if (!Character::isAlive()) {
        enterState(EnemyState::DEAD);
    }
}

void Enemy::draw() const {}
void Enemy::attack(Character&) {}

MeleeEnemy::MeleeEnemy(int x, int y, Player* player)
    : Enemy(MELEE_ENEMY_HP, MELEE_ENEMY_HP, x, y, MELEE_ENEMY_DMG, MELEE_ENEMY_SPEED, player)
{}

void MeleeEnemy::update() {
    if (m_state == EnemyState::DEAD) return;

    int playerX = m_player->x();
    int dist = std::abs(m_x - playerX);

    switch (m_state) {
    case EnemyState::IDLE:
        enterState(EnemyState::CHASE);
        [[fallthrough]];
    case EnemyState::CHASE:
        if (dist > MELEE_ENEMY_RANGE) {
            if (m_x < playerX) m_x += m_speed;
            else if (m_x > playerX) m_x -= m_speed;
        }
        if (dist <= MELEE_ENEMY_RANGE && --m_aiTick <= 0) {
            enterState(EnemyState::ATTACK_WINDUP);
            m_windupTimer = 15;
        }
        break;

    case EnemyState::ATTACK_WINDUP:
        if (--m_windupTimer <= 0) {
            enterState(EnemyState::ATTACK_ACTIVE);
            if (dist <= MELEE_ENEMY_RANGE + 1) {
                m_player->onHit(m_damage);
            }
            enterState(EnemyState::COOLDOWN);
            m_cooldownTimer = MELEE_ATTACK_COOLDOWN;
        }
        break;

    case EnemyState::COOLDOWN:
        if (--m_cooldownTimer <= 0) {
            enterState(EnemyState::CHASE);
            m_aiTick = 10;
        }
        break;

    default: break;
    }
}

void MeleeEnemy::draw() const {}

ArcherEnemy::ArcherEnemy(int x, int y, Player* player, ProjectileManager* pm)
    : Enemy(ARCHER_ENEMY_HP, ARCHER_ENEMY_HP, x, y, ARCHER_ENEMY_DMG, ARCHER_ENEMY_SPEED, player),
      m_projectiles(pm)
{}

void ArcherEnemy::update() {
    if (m_state == EnemyState::DEAD) return;

    int playerX = m_player->x();
    int dist = std::abs(m_x - playerX);

    switch (m_state) {
    case EnemyState::IDLE:
        enterState(EnemyState::CHASE);
        [[fallthrough]];
    case EnemyState::CHASE:
        if (dist < ARCHER_MIN_DIST) {
            if (m_x < playerX) { m_x -= m_speed; if (m_x < 1) m_x = 1; }
            else               { m_x += m_speed; if (m_x > CONSOLE_WIDTH - 1) m_x = CONSOLE_WIDTH - 1; }
        } else if (dist > ARCHER_SHOOT_RANGE) {
            if (m_x < playerX) m_x += m_speed;
            else               m_x -= m_speed;
        }
        if (dist <= ARCHER_SHOOT_RANGE && --m_aiTick <= 0) {
            enterState(EnemyState::ATTACK_WINDUP);
            m_windupTimer = 20;
        }
        break;

    case EnemyState::ATTACK_WINDUP:
        if (--m_windupTimer <= 0) {
            enterState(EnemyState::ATTACK_ACTIVE);
            if (m_projectiles) {
                float dx = static_cast<float>(playerX - m_x);
                float len = std::abs(dx);
                if (len > 0) {
                    dx /= len;
                    m_projectiles->spawn(static_cast<float>(m_x),
                                         static_cast<float>(m_y),
                                         dx, 0.0f, m_damage, false);
                }
            }
            enterState(EnemyState::COOLDOWN);
            m_cooldownTimer = ARCHER_SHOOT_COOLDOWN;
        }
        break;

    case EnemyState::COOLDOWN:
        if (--m_cooldownTimer <= 0) {
            enterState(EnemyState::CHASE);
            m_aiTick = 20;
        }
        break;

    default: break;
    }
}

void ArcherEnemy::draw() const {}

ChargerEnemy::ChargerEnemy(int x, int y, Player* player)
    : Enemy(CHARGER_ENEMY_HP, CHARGER_ENEMY_HP, x, y, CHARGER_ENEMY_DMG, CHARGER_NORMAL_SPEED, player)
{}

void ChargerEnemy::update() {
    if (m_state == EnemyState::DEAD) return;
    int playerX = m_player->x();
    int dist = std::abs(m_x - playerX);

    switch (m_state) {
    case EnemyState::IDLE: enterState(EnemyState::CHASE); [[fallthrough]];
    case EnemyState::CHASE:
        if (dist > CHARGER_CHARGE_RANGE) { if (m_x < playerX) m_x += CHARGER_NORMAL_SPEED; else m_x -= CHARGER_NORMAL_SPEED; }
        if (dist <= CHARGER_CHARGE_RANGE && --m_aiTick <= 0) { enterState(EnemyState::CHARGE_PREPARE); m_windupTimer = CHARGER_PREPARE_TIME; }
        break;
    case EnemyState::CHARGE_PREPARE:
        if (--m_windupTimer <= 0) { enterState(EnemyState::CHARGING); m_windupTimer = 10; }
        break;
    case EnemyState::CHARGING:
        if (m_x < playerX) m_x += CHARGER_CHARGE_SPEED; else m_x -= CHARGER_CHARGE_SPEED;
        if (m_x < 1) m_x = 1; if (m_x > CONSOLE_WIDTH - 1) m_x = CONSOLE_WIDTH - 1;
        if (std::abs(m_x - playerX) < 3) m_player->onHit(m_damage);
        if (--m_windupTimer <= 0) { enterState(EnemyState::COOLDOWN); m_cooldownTimer = CHARGER_CHARGE_COOLDOWN; }
        break;
    case EnemyState::COOLDOWN:
        if (--m_cooldownTimer <= 0) { enterState(EnemyState::CHASE); m_aiTick = 30; }
        break;
    default: break;
    }
}
void ChargerEnemy::draw() const {}
