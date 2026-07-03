#pragma once
#include "Character.h"
#include "Resource.h"
#include <random>
#include <chrono>

class Player;
class ProjectileManager;

class Enemy : public Character {
protected:
    Player* m_player;
    int m_damage;
    int m_speed;
    EnemyState m_state;
    int m_aiTick;
    int m_windupTimer;
    int m_cooldownTimer;
    std::mt19937 m_rng;

    void enterState(EnemyState s);

public:
    Enemy(int hp, int maxHp, int x, int y, int damage, int speed, Player* player);
    virtual ~Enemy() = default;

    EnemyState state() const { return m_state; }
    int  attackDamage() const { return m_damage; }
    bool isAlive() const;
    bool isWindup() const    { return m_state == EnemyState::ATTACK_WINDUP; }
    bool isActive() const    { return m_state == EnemyState::ATTACK_ACTIVE; }
    bool isPreparing() const { return m_state == EnemyState::CHARGE_PREPARE; }
    bool isCharging() const  { return m_state == EnemyState::CHARGING; }

    void onHit(int dmg);
    void attack(Character& target) override;
    virtual void draw() const override;
};

class MeleeEnemy final : public Enemy {
public:
    MeleeEnemy(int x, int y, Player* player);
    void update() override;
    void draw() const override;
};

class ArcherEnemy final : public Enemy {
private:
    ProjectileManager* m_projectiles;

public:
    ArcherEnemy(int x, int y, Player* player, ProjectileManager* pm);
    void update() override;
    void draw() const override;
};

class ChargerEnemy final : public Enemy {
public:
    ChargerEnemy(int x, int y, Player* player);
    void update() override;
    void draw() const override;
};

