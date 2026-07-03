#pragma once
#include "Resource.h"
#include "Player.h"
#include "Boss.h"
#include "Enemy.h"
#include "Projectile.h"
#include "Boon.h"
#include "UIManager.h"
#include <memory>
#include <vector>
#include <chrono>
#include <array>

class GameManager {
public:
    GameManager();
    ~GameManager() = default;

    void run();

private:
    std::unique_ptr<UIManager>        m_ui;
    std::unique_ptr<Player>           m_player;
    std::unique_ptr<Boss>             m_boss;
    std::unique_ptr<ProjectileManager> m_projectiles;
    std::vector<std::unique_ptr<Enemy>> m_enemies;
    BoonSystem m_boonSystem;

    std::array<Boon, 3> m_boonChoices{};
    int  m_boonSelectIndex;

    GameScreen m_screen;
    bool       m_running;
    int        m_roomIndex;
    RoomType   m_roomType;
    bool       m_roomCleared;
    int        m_roomClearTimer;
    bool       m_weaponSelected;

    bool m_keyJ, m_keyK, m_keyL;
    bool m_keyW, m_keyA, m_keyS, m_keyD;
    bool m_keyLeft, m_keyRight;
    bool m_keyShift;
    bool m_keySpace, m_keyR, m_keyEsc;
    bool m_keyUp, m_keyDown;
    bool m_key1, m_key2, m_key3;

    using Clock = std::chrono::steady_clock;
    Clock::time_point m_lastFrame;

    void init();
    void processInput();
    void update();
    void render();

    void handleStartInput();
    void handleWeaponSelectInput();
    void handleBattleInput();
    void handleBoonSelectInput();
    void handleEndInput();

    void handleBattleUpdate();
    void updateEnemies();
    void updateProjectiles();
    void checkEnemyCollisions();
    void checkRoomClear();

    void spawnCombatRoom(int roomIndex);
    void clearRoom();
    void startBossRoom();
    void startBoonSelect();

    void checkWinLose();
    void resetGame();
};
