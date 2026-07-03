#pragma once
#include "Character.h"
#include "Skill.h"
#include "Boon.h"

class ProjectileManager;

class Player final : public Character {
public:
    Player(int x, int y);
    void update() override;
    void draw() const override;
    void attack(Character& target) override;

    void moveLeft();
    void moveRight();
    void moveUp();
    void moveDown();

    void dashLeft();
    void dashRight();
    bool isDashing() const { return m_state == PlayerState::DASHING; }

    void startBlock();
    void stopBlock();
    void tryAttack(Character& target);

    void setWeapon(WeaponType w);
    WeaponType weapon() const { return m_weapon; }
    void shootBow(ProjectileManager& pm);

    int onHitByBoss(int dmg, bool isHeavy);
    int onHit(int dmg);

    PlayerState state()const { return m_state; }
    bool isBlocking()const { return m_state == PlayerState::BLOCKING; }
    bool isAttacking()const { return m_state == PlayerState::ATTACKING; }
    bool isDead()const { return m_state == PlayerState::DEAD; }
    int  weaponRange()const;

    void setPerfectDeflectWindow(bool active) { m_perfectWindow = active; }
    bool consumePerfectDeflect();

    int  comboCount() const{ return m_comboCount; }
    void incrementCombo() { ++m_comboCount; }
    void resetCombo(){ m_comboCount = 0; }

    BoonSystem& boons()       { return m_boons; }
    const BoonSystem& boons() const { return m_boons; }
    int  effectiveDamage() const;
    bool rollCrit() const;
    void heal(int amount);
    void onKill();

    ProjectileManager* projectileManager() const { return m_pm; }
    void setProjectileManager(ProjectileManager* pm) { m_pm = pm; }

    bool isFacingRight() const;
    int  attackVisualTimer() const;

private:
    PlayerState m_state;
    NormalSlash m_skill;
    WeaponType  m_weapon;

    int  m_attackTimer;
    bool m_perfectWindow;
    bool m_perfectDeflected;
    int  m_comboCount;
    int  m_invincibleFrames;

    int  m_dashCooldown;
    int  m_dashTimer;
    int  m_dashDir;
    int  m_maxDashCount;

    int  m_bowCooldown;

    BoonSystem m_boons;
    ProjectileManager* m_pm;

    bool m_facingRight;
    int  m_attackVisualTimer;

    int  m_poisonOnEnemy;

    void enterState(PlayerState s);
    int  baseDamage() const;
};
