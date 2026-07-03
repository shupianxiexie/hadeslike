#pragma once
#include "Resource.h"
#include "Enemy.h"
#include "Projectile.h"
#include "Boon.h"
#include <string>
#include <vector>
#include <windows.h>
#include <array>

class Player;
class Boss;
class GameManager;

class UIManager {
public:
    UIManager();
    ~UIManager();

    void initConsole();

    void drawStartScreen(const Player& player, bool weaponSelected);
    void drawBattleScreen(const Player& player, const Boss* boss,
                          const std::vector<std::unique_ptr<Enemy>>& enemies,
                          const ProjectileManager* projectiles,
                          RoomType roomType, int roomIndex);
    void drawBoonSelectScreen(const std::array<Boon, 3>& choices,
                              int selectedIndex, const Player& player);
    void drawVictoryScreen();
    void drawDefeatScreen();

    void clear();

    void showPerfectDeflect() { m_perfectDeflectFlash = 20; }
    void showDanger()         { m_dangerFlash = 2; }

private:
    HANDLE m_hConsole;
    int m_perfectDeflectFlash;
    int m_dangerFlash;

    void gotoxy(int x, int y);
    void setColor(int fg, int bg = 0);
    void resetColor();

    void drawBar(int x, int y, int width, int current, int max,
                 int fgColor, const std::string& label);

    void drawPlayerBody(const Player& p);
    void drawBossBody(const Boss& b);
    void drawEnemyBody(const Enemy& e);
    void drawChargerBody(const Enemy& e);
    void drawProjectiles(const ProjectileManager& pm);
    void drawBattleEffects(const Player& p, const Boss* b);

    void drawPlayerHUD(const Player& p);
    void drawBossHUD(const Boss& b);
    void drawRoomHUD(RoomType roomType, int roomIndex, int enemyCount);
    void drawBoonHUD(const Player& p);
};
