#pragma once

#include <cstdint>
#include <string>

constexpr int CONSOLE_WIDTH  = 100;
constexpr int CONSOLE_HEIGHT = 40;

constexpr int PLAYER_HP           = 100;
constexpr int PLAYER_MAX_HP       = 100;
constexpr int PLAYER_SPEED        = 2;
constexpr int PLAYER_DASH_DIST    = 6;
constexpr int PLAYER_DASH_COOLDOWN= 30;
constexpr int PLAYER_DASH_FRAMES  = 5;
constexpr int PLAYER_IFRAMES      = 8;

constexpr int BOSS_HP             = 500;
constexpr int BOSS_MAX_HP         = 500;
constexpr int BOSS_CHASE_SPEED    = 1;

constexpr int MELEE_ENEMY_HP        = 60;
constexpr int MELEE_ENEMY_DMG       = 6;
constexpr int MELEE_ENEMY_SPEED     = 1;
constexpr int MELEE_ENEMY_RANGE     = 5;
constexpr int MELEE_ATTACK_COOLDOWN = 40;

constexpr int ARCHER_ENEMY_HP        = 35;
constexpr int ARCHER_ENEMY_DMG       = 5;
constexpr int ARCHER_ENEMY_SPEED     = 1;
constexpr int ARCHER_SHOOT_RANGE     = 20;
constexpr int ARCHER_SHOOT_COOLDOWN  = 60;
constexpr int ARCHER_MIN_DIST        = 8;

constexpr int CHARGER_ENEMY_HP        = 80;
constexpr int CHARGER_ENEMY_DMG       = 15;
constexpr int CHARGER_CHARGE_SPEED    = 5;
constexpr int CHARGER_NORMAL_SPEED    = 1;
constexpr int CHARGER_CHARGE_RANGE    = 15;
constexpr int CHARGER_CHARGE_COOLDOWN = 80;
constexpr int CHARGER_PREPARE_TIME    = 20;

constexpr int PROJECTILE_SPEED   = 2;
constexpr int PROJECTILE_DAMAGE  = 5;
constexpr int PROJECTILE_MAX     = 50;

constexpr int PLAYER_ATK_DMG       = 15;
constexpr int BOSS_ATK_DMG         = 5;
constexpr int BOSS_HEAVY_DMG       = 12;

constexpr int BOSS_AI_TICK_MS       = 600;
constexpr int BOSS_ATTACK_WINDUP_MS = 500;
constexpr int BOSS_HEAVY_WARNING_MS = 1000;
constexpr int BOSS_ATTACK_COOLDOWN  = 1500;
constexpr int BOSS_ATTACK_RANGE     = 10;

enum class WeaponType { SWORD, SPEAR, BOW, COUNT };
constexpr int SWORD_RANGE  = 5;
constexpr int SPEAR_RANGE  = 8;
constexpr int BOW_RANGE    = 30;
constexpr int SWORD_DMG    = 15;
constexpr int SPEAR_DMG    = 12;
constexpr int BOW_DMG      = 10;

constexpr int FRAME_MS = 33;

enum class RoomType { START, COMBAT, BOON_SELECT, BOSS, VICTORY, DEFEAT };
constexpr int MAX_ROOMS     = 5;
constexpr int MAX_ENEMIES   = 6;
constexpr int MAX_PROJECTILES = 50;

enum class BoonGod { ZEUS, POSEIDON, ATHENA, ARES, ARTEMIS, DIONYSUS, APHRODITE, HERMES, COUNT };
enum class BoonRarity { COMMON, RARE, EPIC, LEGENDARY };
constexpr int MAX_BOONS = 8;

enum class GameScreen { START, BATTLE, BOON_SELECT, VICTORY, DEFEAT };

enum class BossState {
    IDLE, CHASE,
    ATTACK_WINDUP, ATTACK_ACTIVE,
    HEAVY_WARNING, HEAVY_ACTIVE,
    COOLDOWN
};

enum class PlayerState {
    IDLE, ATTACKING, BLOCKING, DASHING, DEAD
};

enum class EnemyState {
    CHARGE_PREPARE, CHARGING,
    IDLE, CHASE, ATTACK_WINDUP, ATTACK_ACTIVE, COOLDOWN, DEAD
};

enum class BoonEffectType {
    ATTACK_DMG_UP,
    ATTACK_CRIT,
    ATTACK_CHAIN,
    ATTACK_POISON,
    ATTACK_KNOCKBACK,
    ATTACK_RANGE_UP,
    DEFENSE_HP_UP,
    DEFENSE_DMG_REDUCTION,
    DEFENSE_HEAL_ON_KILL,
    UTILITY_DASH_UP,
    UTILITY_SPEED_UP,
    UTILITY_DASH_DMG,
};

inline const char* boonGodName(BoonGod g) {
    switch (g) {
    case BoonGod::ZEUS:      return "Zeus";
    case BoonGod::POSEIDON:  return "Poseidon";
    case BoonGod::ATHENA:    return "Athena";
    case BoonGod::ARES:      return "Ares";
    case BoonGod::ARTEMIS:   return "Artemis";
    case BoonGod::DIONYSUS:  return "Dionysus";
    case BoonGod::APHRODITE: return "Aphrodite";
    case BoonGod::HERMES:    return "Hermes";
    default:                 return "???";
    }
}

inline const char* weaponName(WeaponType w) {
    switch (w) {
    case WeaponType::SWORD: return "Stygian Blade";
    case WeaponType::SPEAR: return "Eternal Spear";
    case WeaponType::BOW:   return "Heart-Seeking Bow";
    default:                return "Unknown";
    }
}
