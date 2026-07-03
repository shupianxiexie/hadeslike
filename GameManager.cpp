#include "GameManager.h"
#include <windows.h>
#include <algorithm>
#include <cmath>

GameManager::GameManager()
    : m_ui(std::make_unique<UIManager>()),
      m_player(nullptr),
      m_boss(nullptr),
      m_projectiles(std::make_unique<ProjectileManager>()),
      m_screen(GameScreen::START),
      m_running(true),
      m_roomIndex(0),
      m_roomType(RoomType::START),
      m_roomCleared(false),
      m_roomClearTimer(0),
      m_weaponSelected(false),
      m_boonSelectIndex(0),
      m_keyJ(false), m_keyK(false), m_keyL(false),
      m_keyW(false), m_keyA(false), m_keyS(false), m_keyD(false),
      m_keyLeft(false), m_keyRight(false),
      m_keyShift(false),
      m_keySpace(false), m_keyR(false), m_keyEsc(false),
      m_keyUp(false), m_keyDown(false),
      m_key1(false), m_key2(false), m_key3(false),
      m_lastFrame(Clock::now())
{}

void GameManager::init() {
    m_ui->initConsole();
    m_lastFrame = Clock::now();
    m_player = std::make_unique<Player>(CONSOLE_WIDTH / 2 - 3, 18);
    m_player->setProjectileManager(m_projectiles.get());
}

void GameManager::resetGame() {
    m_player = std::make_unique<Player>(CONSOLE_WIDTH / 2 - 3, 18);
    m_player->setProjectileManager(m_projectiles.get());
    m_boss.reset();
    m_enemies.clear();
    m_projectiles->clear();
    m_boonSystem.clear();
    m_roomIndex = 0;
    m_roomCleared = false;
    m_roomClearTimer = 0;
    m_weaponSelected = false;
    m_boonSelectIndex = 0;
    m_screen = GameScreen::START;
}

void GameManager::run() {
    init();

    while (m_running) {
        auto frameStart = Clock::now();

        processInput();
        update();
        render();

        auto frameEnd = Clock::now();
        auto elapsed = std::chrono::duration_cast<std::chrono::milliseconds>(
            frameEnd - frameStart);
        int sleepMs = FRAME_MS - static_cast<int>(elapsed.count());
        if (sleepMs > 0) {
            Sleep(sleepMs);
        }
    }
}

void GameManager::processInput() {
    m_keyJ     = (GetAsyncKeyState(0x4A) & 0x8000) != 0;
    m_keyK     = (GetAsyncKeyState(0x4B) & 0x8000) != 0;
    m_keyL     = (GetAsyncKeyState(0x4C) & 0x8000) != 0;
    m_keyW     = (GetAsyncKeyState(0x57) & 0x8000) != 0;
    m_keyA     = (GetAsyncKeyState(0x41) & 0x8000) != 0;
    m_keyS     = (GetAsyncKeyState(0x53) & 0x8000) != 0;
    m_keyD     = (GetAsyncKeyState(0x44) & 0x8000) != 0;
    m_keyLeft  = (GetAsyncKeyState(VK_LEFT)  & 0x8000) != 0;
    m_keyRight = (GetAsyncKeyState(VK_RIGHT) & 0x8000) != 0;
    m_keyUp    = (GetAsyncKeyState(VK_UP)    & 0x8000) != 0;
    m_keyDown  = (GetAsyncKeyState(VK_DOWN)  & 0x8000) != 0;
    m_keyShift = (GetAsyncKeyState(VK_SHIFT) & 0x8000) != 0;
    m_keySpace = (GetAsyncKeyState(VK_SPACE) & 0x8000) != 0;
    m_keyR     = (GetAsyncKeyState(0x52) & 0x8000) != 0;
    m_keyEsc   = (GetAsyncKeyState(VK_ESCAPE) & 0x8000) != 0;
    m_key1     = (GetAsyncKeyState(0x31) & 0x8000) != 0;
    m_key2     = (GetAsyncKeyState(0x32) & 0x8000) != 0;
    m_key3     = (GetAsyncKeyState(0x33) & 0x8000) != 0;

    switch (m_screen) {
    case GameScreen::START:handleStartInput();break;
    case GameScreen::BOON_SELECT: handleBoonSelectInput();break;
    case GameScreen::BATTLE:handleBattleInput();break;
    case GameScreen::VICTORY:
    case GameScreen::DEFEAT:handleEndInput();break;
    }
}

void GameManager::handleStartInput() {
    if (!m_weaponSelected) {
        handleWeaponSelectInput();
        return;
    }
    if (m_keySpace) {
        m_roomIndex = 1;
        spawnCombatRoom(m_roomIndex);
        m_screen = GameScreen::BATTLE;
    }
    if (m_keyEsc) m_running = false;
}

void GameManager::handleWeaponSelectInput() {
    if (m_key1) { m_player->setWeapon(WeaponType::SWORD); m_weaponSelected = true; }
    if (m_key2) { m_player->setWeapon(WeaponType::SPEAR); m_weaponSelected = true; }
    if (m_key3) { m_player->setWeapon(WeaponType::BOW);   m_weaponSelected = true; }
}

void GameManager::handleBattleInput() {
    if (!m_player) return;

    if (m_keyA || m_keyLeft)  m_player->moveLeft();
    if (m_keyD || m_keyRight) m_player->moveRight();
    if (m_keyW || m_keyUp)    m_player->moveUp();
    if (m_keyS || m_keyDown)  m_player->moveDown();

    static bool prevShift = false;
    if (m_keyShift && !prevShift) {
        if (m_keyA || m_keyLeft)       m_player->dashLeft();
        else if (m_keyD || m_keyRight) m_player->dashRight();
        else                           m_player->dashRight();
    }
    prevShift = m_keyShift;

    static bool prevJ = false;
    if (m_keyJ && !prevJ) {

        if (m_roomType == RoomType::BOSS && m_boss) {
            m_player->tryAttack(*m_boss);
            if (!m_boss->isAlive()) {
                m_screen = GameScreen::VICTORY;
                return;
            }
        }
        for (auto& enemy : m_enemies) {
            if (enemy->isAlive() && m_player->inRange(*enemy, m_player->weaponRange())) {
                m_player->tryAttack(*enemy);
                if (!enemy->isAlive()) {
                    m_player->onKill();
                }
                break;
            }
        }
    }
    prevJ = m_keyJ;

    static bool prevL = false;
    if (m_keyL && !prevL && m_player->weapon() == WeaponType::BOW) {
        m_player->shootBow(*m_projectiles);
    }
    prevL = m_keyL;

    if (m_keyK) {
        m_player->startBlock();
        if (m_roomType == RoomType::BOSS && m_boss && m_boss->isInWindup()) {
            m_player->setPerfectDeflectWindow(true);
        }
    } else {
        m_player->stopBlock();
        m_player->setPerfectDeflectWindow(false);
    }
}

void GameManager::handleBoonSelectInput() {
    static bool prevUp = false, prevDown = false, prevSpace = false;
    if (m_keyUp && !prevUp) {
        m_boonSelectIndex = (m_boonSelectIndex - 1 + 3) % 3;
    }
    if (m_keyDown && !prevDown) {
        m_boonSelectIndex = (m_boonSelectIndex + 1) % 3;
    }
    if (m_keySpace && !prevSpace) {
        m_boonSystem.addBoon(m_boonChoices[m_boonSelectIndex]);
        ++m_roomIndex;
        if (m_roomIndex >= MAX_ROOMS) {
            startBossRoom();
        } else {
            spawnCombatRoom(m_roomIndex);
        }
        m_screen = GameScreen::BATTLE;
    }
    prevUp = m_keyUp; prevDown = m_keyDown; prevSpace = m_keySpace;
}

void GameManager::handleEndInput() {
    if (m_keyR)   resetGame();
    if (m_keyEsc) m_running = false;
}

void GameManager::spawnCombatRoom(int roomIndex) {
    m_enemies.clear();
    m_projectiles->clear();
    m_roomType = RoomType::COMBAT;
    m_roomCleared = false;
    m_roomClearTimer = 0;

    if (!m_player) {
        m_player = std::make_unique<Player>(CONSOLE_WIDTH / 2 - 3, 18);
        m_player->setProjectileManager(m_projectiles.get());
    }

    int enemyCount = (std::min)(roomIndex + 1, MAX_ENEMIES);

    for (int i = 0; i < enemyCount; ++i) {
        int ex = 10 + (i % 3) * 25 + (rand() % 10);
        int ey = 8 + (i / 3) * 5;

        if (roomIndex >= 3 && i == enemyCount - 1) {
            m_enemies.push_back(std::make_unique<ChargerEnemy>(ex, ey, m_player.get()));
        } else if (roomIndex >= 2 && i % 3 == 1) {
            m_enemies.push_back(std::make_unique<ArcherEnemy>(ex, ey, m_player.get(), m_projectiles.get()));
        } else {
            m_enemies.push_back(std::make_unique<MeleeEnemy>(ex, ey, m_player.get()));
        }
    }
}

void GameManager::startBossRoom() {
    m_enemies.clear();
    m_projectiles->clear();
    m_roomType = RoomType::BOSS;
    m_roomCleared = false;

    if (!m_player) {
        m_player = std::make_unique<Player>(CONSOLE_WIDTH / 2 - 3, 18);
        m_player->setProjectileManager(m_projectiles.get());
    }

    m_boss = std::make_unique<Boss>(CONSOLE_WIDTH / 2 + 3, 10, *m_player);
}

void GameManager::startBoonSelect() {
    m_screen = GameScreen::BOON_SELECT;
    m_boonChoices = m_boonSystem.generateChoices();
    m_boonSelectIndex = 0;
}

void GameManager::clearRoom() {
    m_enemies.clear();
    m_projectiles->clear();
    m_roomCleared = true;
    startBoonSelect();
}

void GameManager::update() {
    if (m_screen == GameScreen::BATTLE) {
        handleBattleUpdate();
    }
}

void GameManager::handleBattleUpdate() {
    if (!m_player) return;

    m_player->update();

    if (m_roomType == RoomType::BOSS && m_boss) {
        m_boss->update();
        if (m_player->consumePerfectDeflect()) {
            m_boss->onPerfectDeflected();
            m_ui->showPerfectDeflect();
        }
        if (m_boss->isHeavyWarning()) {
            m_ui->showDanger();
        }

    }

    if (m_roomType == RoomType::COMBAT) {
        updateEnemies();
        updateProjectiles();
        checkEnemyCollisions();
        checkRoomClear();
    }

    checkWinLose();
}

void GameManager::updateEnemies() {
    for (auto& enemy : m_enemies) {
        if (enemy->isAlive()) {
            enemy->update();

            if (enemy->state() == EnemyState::ATTACK_ACTIVE &&
                enemy->inRange(*m_player, MELEE_ENEMY_RANGE + 1)) {
                int result = m_player->onHit(enemy->attackDamage());
                if (result == 2) {
                    enemy->onHit(0);
                }
            }
        }
    }
}

void GameManager::updateProjectiles() {
    m_projectiles->update();

    m_projectiles->forEachActiveMutable([&](Projectile& p, int idx) {
        int px = static_cast<int>(p.x);
        int py = static_cast<int>(p.y);

        if (p.isPlayerOwned) {
            for (auto& enemy : m_enemies) {
                if (enemy->isAlive() &&
                    std::abs(px - enemy->x()) < 3 &&
                    std::abs(py - enemy->y()) < 2) {
                    enemy->onHit(p.damage + m_player->boons().totalAttackBonus());
                    m_projectiles->destroy(idx);
                    if (!enemy->isAlive()) m_player->onKill();
                    return;
                }
            }
            if (m_boss && m_boss->isAlive() &&
                std::abs(px - m_boss->x()) < 4 &&
                std::abs(py - m_boss->y()) < 3) {
                m_boss->takeDamage(p.damage);
                
                m_projectiles->destroy(idx);
            }
        } else {
            if (std::abs(px - m_player->x()) < 3 &&
                std::abs(py - m_player->y()) < 3) {
                m_player->onHit(p.damage);
                m_projectiles->destroy(idx);
            }
        }
    });
}

void GameManager::checkEnemyCollisions() {
    if (m_player->isDashing()) {
        int dashDmg = m_player->boons().dashDamage();
        if (dashDmg > 0) {
            for (auto& enemy : m_enemies) {
                if (enemy->isAlive() && m_player->inRange(*enemy, 3)) {
                    enemy->onHit(dashDmg);
                }
            }
        }
    }
}

void GameManager::checkRoomClear() {
    if (m_roomCleared) return;

    bool allDead = true;
    for (auto& enemy : m_enemies) {
        if (enemy->isAlive()) { allDead = false; break; }
    }
    if (allDead) {
        m_roomClearTimer++;
        if (m_roomClearTimer > 40) {
            clearRoom();
        }
    }
}

void GameManager::checkWinLose() {
    if (!m_player) return;
    if (m_player->isDead()) {
        m_screen = GameScreen::DEFEAT;
    }
}

void GameManager::render() {
    switch (m_screen) {
    case GameScreen::START:
        m_ui->drawStartScreen(*m_player, m_weaponSelected);
        break;
    case GameScreen::BATTLE:
        m_ui->drawBattleScreen(*m_player, m_boss.get(), m_enemies,
                               m_projectiles.get(), m_roomType, m_roomIndex);
        break;
    case GameScreen::BOON_SELECT:
        m_ui->drawBoonSelectScreen(m_boonChoices, m_boonSelectIndex, *m_player);
        break;
    case GameScreen::VICTORY:
        m_ui->drawVictoryScreen();
        break;
    case GameScreen::DEFEAT:
        m_ui->drawDefeatScreen();
        break;
    }
}
