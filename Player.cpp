#include "Player.h"
#include "Projectile.h"
#include <algorithm>
#include <random>
#include <chrono>

Player::Player(int x, int y)
    : Character(PLAYER_HP, PLAYER_MAX_HP, x, y),
      m_state(PlayerState::IDLE), m_skill(),
      m_weapon(WeaponType::SWORD),
      m_attackTimer(0), m_perfectWindow(false), m_perfectDeflected(false),
      m_comboCount(0), m_invincibleFrames(0),
      m_dashCooldown(0), m_dashTimer(0), m_dashDir(0),
      m_maxDashCount(1),
      m_bowCooldown(0),
      m_facingRight(true),
      m_attackVisualTimer(0),
      m_poisonOnEnemy(0),
      m_pm(nullptr)
{}

void Player::enterState(PlayerState s) { m_state = s; }

void Player::setWeapon(WeaponType w) {
    m_weapon = w;
    m_bowCooldown = 0;
}

int Player::weaponRange() const {
    switch (m_weapon) {
    case WeaponType::SWORD: return SWORD_RANGE;
    case WeaponType::SPEAR: return SPEAR_RANGE;
    case WeaponType::BOW:   return BOW_RANGE;
    default:                return 5;
    }
}

int Player::baseDamage() const {
    switch (m_weapon) {
    case WeaponType::SWORD: return SWORD_DMG;
    case WeaponType::SPEAR: return SPEAR_DMG;
    case WeaponType::BOW:   return BOW_DMG;
    default:                return PLAYER_ATK_DMG;
    }
}

int Player::effectiveDamage() const {
    int dmg = baseDamage() + m_boons.totalAttackBonus();
    if (rollCrit()) dmg = dmg * 2;
    return dmg;
}

bool Player::rollCrit() const {
    float chance = m_boons.critChance();
    if (chance <= 0.0f) return false;
    static thread_local std::mt19937 rng(static_cast<unsigned>(
        std::chrono::steady_clock::now().time_since_epoch().count()));
    static thread_local std::uniform_real_distribution<float> dist(0.0f, 1.0f);
    return dist(rng) < chance;
}

void Player::heal(int amount) {
    m_hp = std::min(m_hp + amount, m_maxHp + m_boons.totalHpBonus());
}

void Player::onKill() {
    int healAmt = m_boons.healOnKill();
    if (healAmt > 0) heal(healAmt);
}

void Player::moveLeft() {
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING) return;
    int spd = PLAYER_SPEED + m_boons.speedBonus();
    m_facingRight = false;
    m_x = std::max(3, m_x - spd);
}
void Player::moveRight() {
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING) return;
    int spd = PLAYER_SPEED + m_boons.speedBonus();
    m_facingRight = true;
    m_x = std::min(CONSOLE_WIDTH - 7, m_x + spd);
}
void Player::moveUp() {
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING) return;
    m_y = std::max(6, m_y - 1);
}
void Player::moveDown() {
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING) return;
    m_y = std::min(CONSOLE_HEIGHT - 10, m_y + 1);
}

void Player::dashLeft() {
    m_facingRight = false;
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING || m_state == PlayerState::ATTACKING) return;
    if (m_dashCooldown > 0) return;
    enterState(PlayerState::DASHING);
    m_dashDir = -1;
    m_dashTimer = PLAYER_DASH_FRAMES;
    m_invincibleFrames = PLAYER_DASH_FRAMES + 2;
    m_dashCooldown = PLAYER_DASH_COOLDOWN;
}

void Player::dashRight() {
    m_facingRight = true;
    if (m_state == PlayerState::DEAD) return;
    if (m_state == PlayerState::DASHING || m_state == PlayerState::ATTACKING) return;
    if (m_dashCooldown > 0) return;
    enterState(PlayerState::DASHING);
    m_dashDir = 1;
    m_dashTimer = PLAYER_DASH_FRAMES;
    m_invincibleFrames = PLAYER_DASH_FRAMES + 2;
    m_dashCooldown = PLAYER_DASH_COOLDOWN;
}

void Player::startBlock() {
    if (m_state == PlayerState::DEAD ||
        m_state == PlayerState::ATTACKING || m_state == PlayerState::DASHING) return;
    enterState(PlayerState::BLOCKING);
}
void Player::stopBlock() {
    if (m_state == PlayerState::BLOCKING) enterState(PlayerState::IDLE);
}

void Player::tryAttack(Character& target) {
    if (m_state == PlayerState::DEAD ||
        m_state == PlayerState::ATTACKING || m_state == PlayerState::DASHING) return;

    enterState(PlayerState::ATTACKING);
    m_attackTimer = 8;
    m_attackVisualTimer = 8;

    if (inRange(target, weaponRange())) {
        int dmg = effectiveDamage();
        target.takeDamage(dmg);
        incrementCombo();

        if (m_boons.poisonDamage() > 0) {
            m_poisonOnEnemy = m_boons.poisonDamage();
        }

        int kb = m_boons.knockbackDist();
        if (kb > 0 && this->x() < target.x()) {
            target.setX(std::min(CONSOLE_WIDTH - 1, target.x() + kb));
        } else if (kb > 0) {
            target.setX(std::max(1, target.x() - kb));
        }

        int chain = m_boons.chainDamage();
        if (chain > 0) {
            target.takeDamage(chain);
        }
    } else {
        resetCombo();
    }
}

void Player::attack(Character& target) { tryAttack(target); }

void Player::shootBow(ProjectileManager& pm) {
    if (m_weapon != WeaponType::BOW) return;
    if (m_bowCooldown > 0) return;
    if (m_state == PlayerState::DEAD ||
        m_state == PlayerState::ATTACKING || m_state == PlayerState::DASHING) return;

    enterState(PlayerState::ATTACKING);
    m_attackTimer = 12;
    m_attackVisualTimer = 12;
    m_bowCooldown = 25;

    float px = static_cast<float>(m_x);
    float py = static_cast<float>(m_y);
    pm.spawn(px, py, (m_facingRight ? 1.0f : -1.0f), 0.0f, effectiveDamage(), true);
}

int Player::onHitByBoss(int dmg, bool isHeavy) {
    if (m_invincibleFrames > 0) return -1;

    int actualDmg = static_cast<int>(dmg * (1.0f - m_boons.damageReduction()));
    if (actualDmg < 1) actualDmg = 1;

    if (m_state == PlayerState::BLOCKING) {
        if (m_perfectWindow) {
            m_perfectWindow = false; m_perfectDeflected = true;
            m_invincibleFrames = 6; return 2;
        }
        actualDmg = actualDmg / 3;
        if (actualDmg < 1) actualDmg = 0;
        takeDamage(actualDmg);
        m_invincibleFrames = 3; return 1;
    }
    takeDamage(actualDmg);
    m_invincibleFrames = 10;
    if (!isAlive()) enterState(PlayerState::DEAD);
    return 0;
}

int Player::onHit(int dmg) {
    if (m_invincibleFrames > 0) return -1;

    int actualDmg = static_cast<int>(dmg * (1.0f - m_boons.damageReduction()));
    if (actualDmg < 1) actualDmg = 1;

    if (m_state == PlayerState::BLOCKING) {
        actualDmg = actualDmg / 3;
        if (actualDmg < 1) actualDmg = 0;
        takeDamage(actualDmg);
        m_invincibleFrames = 3; return 1;
    }
    takeDamage(actualDmg);
    m_invincibleFrames = 10;
    if (!isAlive()) enterState(PlayerState::DEAD);
    return 0;
}

bool Player::consumePerfectDeflect() {
    bool r = m_perfectDeflected; m_perfectDeflected = false; return r;
}

void Player::update() {
    m_perfectDeflected = false;

    if (m_state == PlayerState::DEAD) return;

    if (m_state == PlayerState::DASHING) {
        m_x += m_dashDir * 2;
        m_x = std::max(1, std::min(CONSOLE_WIDTH - 5, m_x));
        if (--m_dashTimer <= 0) {
            enterState(PlayerState::IDLE);
        }
    }

    if (m_state == PlayerState::ATTACKING) {
        if (--m_attackTimer <= 0) enterState(PlayerState::IDLE);
    }
    if (m_attackVisualTimer > 0 && m_state != PlayerState::ATTACKING) --m_attackVisualTimer;

    if (m_dashCooldown > 0 && m_state != PlayerState::DASHING) --m_dashCooldown;
    if (m_bowCooldown > 0) --m_bowCooldown;
    if (m_invincibleFrames > 0) --m_invincibleFrames;

    m_maxHp = PLAYER_MAX_HP + m_boons.totalHpBonus();
    if (m_hp > m_maxHp) m_hp = m_maxHp;
}

void Player::draw() const {}

bool Player::isFacingRight() const { return m_facingRight; }
int Player::attackVisualTimer() const { return m_attackVisualTimer; }
