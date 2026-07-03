#include "UIManager.h"
#include "Player.h"
#include "Boss.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <cmath>

UIManager::UIManager()
    : m_hConsole(nullptr),
      m_perfectDeflectFlash(0),
      m_dangerFlash(0)
{}

UIManager::~UIManager() {
    resetColor();
}

void UIManager::initConsole() {
    m_hConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    SMALL_RECT rect = {0, 0, static_cast<SHORT>(CONSOLE_WIDTH - 1),
                       static_cast<SHORT>(CONSOLE_HEIGHT - 1)};
    SetConsoleWindowInfo(m_hConsole, TRUE, &rect);

    COORD bufSize = {static_cast<SHORT>(CONSOLE_WIDTH),
                     static_cast<SHORT>(CONSOLE_HEIGHT)};
    SetConsoleScreenBufferSize(m_hConsole, bufSize);

    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(m_hConsole, &cursorInfo);
    cursorInfo.bVisible = FALSE;
    SetConsoleCursorInfo(m_hConsole, &cursorInfo);

    SetConsoleTitle(TEXT("Hades-Like"));
}

void UIManager::gotoxy(int x, int y) {
    COORD pos = {static_cast<SHORT>(x), static_cast<SHORT>(y)};
    SetConsoleCursorPosition(m_hConsole, pos);
}

void UIManager::setColor(int fg, int bg) {
    SetConsoleTextAttribute(m_hConsole, static_cast<WORD>(fg | (bg << 4)));
}

void UIManager::resetColor() {
    SetConsoleTextAttribute(m_hConsole, 7);
}

void UIManager::clear() {
    gotoxy(0, 0);
    setColor(7, 0);
    DWORD written;
    FillConsoleOutputCharacterA(m_hConsole, ' ', CONSOLE_WIDTH * CONSOLE_HEIGHT, {0, 0}, &written);
    FillConsoleOutputAttribute(m_hConsole, 7, CONSOLE_WIDTH * CONSOLE_HEIGHT, {0, 0}, &written);
}

void UIManager::drawBar(int x, int y, int width,
                        int current, int max,
                        int fgColor, const std::string& label) {
    setColor(15);
    gotoxy(x, y);
    std::cout << std::left << std::setw(15) << label;

    int barStart = x + 15;
    int filled = (max > 0) ? (current * width / max) : 0;
    if (filled < 0) filled = 0;
    if (filled > width) filled = width;

    setColor(8);
    for (int i = 0; i < width; ++i) {
        gotoxy(barStart + i, y);
        std::cout << ' ';
    }

    setColor(fgColor);
    for (int i = 0; i < filled; ++i) {
        gotoxy(barStart + i, y);
        std::cout << ' ';
    }

    setColor(15);
    gotoxy(barStart + width + 2, y);
    std::cout << current << "/" << max;
}

void UIManager::drawStartScreen(const Player& player, bool weaponSelected) {
    clear();
    int midX = CONSOLE_WIDTH / 2;

    setColor(14);
    gotoxy(midX - 22, 3);  std::cout << "============================================";
    gotoxy(midX - 22, 4);  std::cout << "                                          ";
    gotoxy(midX - 10, 5);  std::cout << "H A D E S   -   L I K E";
    gotoxy(midX - 6,  6);  std::cout << "Roguelite Dungeon";
    gotoxy(midX - 22, 7);  std::cout << "                                          ";
    gotoxy(midX - 22, 8);  std::cout << "============================================";

    if (!weaponSelected) {
        setColor(11);
        gotoxy(midX - 16, 11); std::cout << "===== Choose Your Weapon =====";

        int yp = 14;
        setColor(15);
        gotoxy(midX - 18, yp);        std::cout << "[1] ";
        setColor(12);
        gotoxy(midX - 14, yp);        std::cout << "Stygian Blade";
        setColor(8);
        gotoxy(midX, yp);             std::cout << "  (Sword - balanced, mid range)";

        setColor(15);
        gotoxy(midX - 18, yp + 2);    std::cout << "[2] ";
        setColor(10);
        gotoxy(midX - 14, yp + 2);    std::cout << "Eternal Spear";
        setColor(8);
        gotoxy(midX, yp + 2);         std::cout << "   (Spear - long reach, fast)";

        setColor(15);
        gotoxy(midX - 18, yp + 4);    std::cout << "[3] ";
        setColor(11);
        gotoxy(midX - 14, yp + 4);    std::cout << "Heart-Seeking Bow";
        setColor(8);
        gotoxy(midX, yp + 4);         std::cout << " (Bow - ranged, press L to shoot)";
    } else {
        setColor(10);
        gotoxy(midX - 12, 12); std::cout << "Weapon: ";
        setColor(14);
        std::cout << weaponName(player.weapon());

        setColor(15);
        gotoxy(midX - 18, 16); std::cout << "[ Controls ]";
        setColor(7);
        gotoxy(midX - 18, 18); std::cout << "  WASD / Arrows  -  Move";
        gotoxy(midX - 18, 19); std::cout << "  Shift + Dir    -  Dash";
        gotoxy(midX - 18, 20); std::cout << "  J              -  Attack";
        gotoxy(midX - 18, 21); std::cout << "  K (hold)       -  Block";
        gotoxy(midX - 18, 22); std::cout << "  L              -  Bow Shoot (Bow only)";

        if (!player.boons().activeBoons().empty()) {
            setColor(14);
            gotoxy(midX - 12, 25); std::cout << "Active Boons: ";
            setColor(11);
            auto& boons = player.boons().activeBoons();
            for (size_t i = 0; i < boons.size(); ++i) {
                gotoxy(midX - 12, 26 + static_cast<int>(i));
                std::cout << "  " << boons[i].name;
            }
        }

        setColor(10);
        gotoxy(midX - 12, 32); std::cout << "Press SPACE to descend...";
    }

    setColor(8);
    gotoxy(midX - 8, 36); std::cout << "ESC to Exit";

    resetColor();
    gotoxy(0, CONSOLE_HEIGHT - 1);
}

void UIManager::drawBattleScreen(const Player& player, const Boss* boss,
                                  const std::vector<std::unique_ptr<Enemy>>& enemies,
                                  const ProjectileManager* projectiles,
                                  RoomType roomType, int roomIndex) {
    clear();

    if (roomType == RoomType::BOSS && boss) {
        drawBossHUD(*boss);
    }
    drawPlayerHUD(player);

    int aliveCount = 0;
    for (auto& e : enemies) if (e->isAlive()) ++aliveCount;
    drawRoomHUD(roomType, roomIndex, aliveCount);

    // Entities bottom-up for clean overlap
    if (roomType == RoomType::BOSS && boss) {
        drawBossBody(*boss);
    }
    for (auto& e : enemies) {
        if (e->isAlive()) {
            if (dynamic_cast<const ChargerEnemy*>(e.get())) {
                drawChargerBody(*e);
            } else {
                drawEnemyBody(*e);
            }
        }
    }
    drawPlayerBody(player);

    if (projectiles) drawProjectiles(*projectiles);

    drawBattleEffects(player, boss);

    drawBoonHUD(player);

    setColor(8);
    gotoxy(2, CONSOLE_HEIGHT - 2);
    std::cout << "J:Attack  K:Block  Shift:Dash  WASD:Move";
    if (player.weapon() == WeaponType::BOW) {
        std::cout << "  L:Shoot";
    }

    resetColor();
    gotoxy(0, CONSOLE_HEIGHT - 1);
}

void UIManager::drawPlayerHUD(const Player& p) {
    drawBar(2, CONSOLE_HEIGHT - 8, 50, p.hp(), p.maxHp(), 9, "HP");

    std::string stateText;
    int stateColor = 8;
    switch (p.state()) {
    case PlayerState::IDLE:      stateText = "IDLE";            stateColor = 8;  break;
    case PlayerState::ATTACKING: stateText = "ATTACKING";       stateColor = 11; break;
    case PlayerState::BLOCKING:  stateText = "BLOCKING";        stateColor = 10; break;
    case PlayerState::DASHING:   stateText = "DASHING";         stateColor = 11; break;
    case PlayerState::DEAD:      stateText = "DEAD";            stateColor = 12; break;
    }
    setColor(stateColor);
    gotoxy(54, CONSOLE_HEIGHT - 7);
    std::cout << stateText;

    if (p.comboCount() > 1) {
        setColor(14);
        gotoxy(70, CONSOLE_HEIGHT - 7);
        std::cout << "Combo x" << p.comboCount();
    }
}

void UIManager::drawBossHUD(const Boss& b) {
    drawBar(2, 2, 50, b.hp(), b.maxHp(), 12, "Boss HP");

    std::string stateText;
    int stateColor = 8;
    switch (b.state()) {
    case BossState::IDLE:          stateText = "IDLE";         stateColor = 8;  break;
    case BossState::CHASE:         stateText = "CHASE";        stateColor = 14; break;
    case BossState::ATTACK_WINDUP: stateText = "WINDUP";       stateColor = 11; break;
    case BossState::ATTACK_ACTIVE: stateText = "ATTACK!";      stateColor = 12; break;
    case BossState::HEAVY_WARNING: stateText = "DANGER!";      stateColor = 12; break;
    case BossState::HEAVY_ACTIVE:  stateText = "HEAVY!";       stateColor = 12; break;
    case BossState::COOLDOWN:      stateText = "RECOVER";      stateColor = 10; break;
    }
    setColor(stateColor);
    gotoxy(54, 3);
    std::cout << stateText;
}

void UIManager::drawRoomHUD(RoomType roomType, int roomIndex, int enemyCount) {
    setColor(14);
    gotoxy(2, 1);
    if (roomType == RoomType::BOSS) {
        std::cout << "===== BOSS ROOM =====";
    } else {
        std::cout << "Room " << roomIndex << "/" << (MAX_ROOMS - 1)
                  << "   Enemies: " << enemyCount;
    }
}

void UIManager::drawPlayerBody(const Player& p) {
    int x = p.x();
    int y = p.y();
    bool fr = p.isFacingRight();

    if (p.isDead()) {
        setColor(8);
        gotoxy(x - 2, y);     std::cout << "R.I.P";
        gotoxy(x - 2, y + 1); std::cout << "     ";
        gotoxy(x - 2, y + 2); std::cout << "     ";
        gotoxy(x - 2, y + 3); std::cout << "     ";
        gotoxy(x - 2, y + 4); std::cout << "     ";
        return;
    }

    int color = 11;
    if (p.isBlocking())      color = 10;
    else if (p.isAttacking()) color = 11;
    else if (p.isDashing())   color = 13;

    setColor(color);

    gotoxy(x - 1, y);     std::cout << " O ";
    gotoxy(x - 1, y + 1); std::cout << "/ \\";
    if (p.isBlocking()) {
        gotoxy(x - 1, y + 2); std::cout << "-I-";
    } else if (p.isAttacking()) {
        if (fr) { gotoxy(x - 1, y + 2); std::cout << "/|>"; } else { gotoxy(x - 1, y + 2); std::cout << "<|\\"; }
    } else if (p.isDashing()) {
        if (fr) { gotoxy(x - 1, y + 2); std::cout << ">>>"; } else { gotoxy(x - 1, y + 2); std::cout << "<<<"; }
    } else {
        gotoxy(x - 1, y + 2); std::cout << "/|\\";
    }
    gotoxy(x - 1, y + 3); std::cout << " | ";
    gotoxy(x - 1, y + 4); std::cout << "/ \\";

    setColor(15);
    gotoxy(x - 2, y - 1); std::cout << "Zagreus";
}

void UIManager::drawBossBody(const Boss& b) {
    int x = b.x();
    int y = b.y();

    if (!b.isAlive()) {
        setColor(8);
        gotoxy(x - 3, y + 1); std::cout << " DEFEATED ";
        return;
    }

    int color = 12;
    if (b.state() == BossState::COOLDOWN) color = 8;

    setColor(color);

    gotoxy(x - 4, y);     std::cout << "   /\\   ";
    gotoxy(x - 4, y + 1); std::cout << "  /  \\  ";
    gotoxy(x - 4, y + 2); std::cout << " / OO \\ ";
    gotoxy(x - 4, y + 3); std::cout << " | /\\ | ";
    gotoxy(x - 4, y + 4); std::cout << " | || | ";
    gotoxy(x - 4, y + 5); std::cout << " | || | ";
    gotoxy(x - 4, y + 6); std::cout << "/  ||  \\";

    setColor(15);
    gotoxy(x - 1, y - 1); std::cout << "Hades";
}

void UIManager::drawEnemyBody(const Enemy& e) {
    int x = e.x();
    int y = e.y();
    if (!e.isAlive()) return;

    int color = 12;
    if (e.isWindup()) color = 11;

    setColor(color);

    gotoxy(x - 1, y);     std::cout << " o ";
    if (e.isWindup() || e.isActive()) {
        gotoxy(x - 1, y + 1); std::cout << ">|<";
    } else if (e.isPreparing()) {
        gotoxy(x - 1, y + 1); std::cout << "-|-";
    } else {
        gotoxy(x - 1, y + 1); std::cout << "/|\\";
    }
    gotoxy(x - 1, y + 2); std::cout << "/ \\";
    gotoxy(x - 1, y + 3); std::cout << "_ _";
}

void UIManager::drawChargerBody(const Enemy& e) {
    int x = e.x();
    int y = e.y();
    if (!e.isAlive()) return;

    int color = 12;
    if (e.isPreparing()) color = 12;
    else if (e.isCharging()) color = 14;

    setColor(color);

    if (e.isPreparing()) {
        gotoxy(x - 2, y);     std::cout << " [!!] ";
        gotoxy(x - 2, y + 1); std::cout << "| oo |";
        gotoxy(x - 2, y + 2); std::cout << "|____|";
    } else if (e.isCharging()) {
        gotoxy(x - 3, y);     std::cout << ">>[==]>>";
        gotoxy(x - 3, y + 1); std::cout << "  |oo|  ";
        gotoxy(x - 3, y + 2); std::cout << "  |__|  ";
    } else {
        gotoxy(x - 2, y);     std::cout << " [==] ";
        gotoxy(x - 2, y + 1); std::cout << " |oo| ";
        gotoxy(x - 2, y + 2); std::cout << " |__| ";
    }
}

void UIManager::drawProjectiles(const ProjectileManager& pm) {
    pm.forEachActive([&](const Projectile& p, int) {
        int px = static_cast<int>(p.x);
        int py = static_cast<int>(p.y);
        if (px >= 0 && px < CONSOLE_WIDTH && py >= 0 && py < CONSOLE_HEIGHT) {
            if (p.isPlayerOwned) {
                setColor(11);
                gotoxy(px, py); std::cout << ">";
            } else {
                setColor(12);
                gotoxy(px, py); std::cout << "*";
            }
        }
    });
}

void UIManager::drawBattleEffects(const Player& p, const Boss* b) {
    int midX = CONSOLE_WIDTH / 2;

    if (m_perfectDeflectFlash > 0) {
        setColor(14);
        gotoxy(midX - 8, CONSOLE_HEIGHT / 2);
        std::cout << " PERFECT DEFLECT! ";
        --m_perfectDeflectFlash;
    }

    if (m_dangerFlash > 0) {
        setColor(12);
        gotoxy(midX - 1, CONSOLE_HEIGHT / 2 + 1);
        std::cout << "!!!";
        --m_dangerFlash;
    }
}

void UIManager::drawBoonHUD(const Player& p) {
    auto& boons = p.boons().activeBoons();
    if (boons.empty()) return;

    setColor(8);
    gotoxy(70, 1);
    std::cout << "Boons: " << boons.size();
    for (size_t i = 0; i < boons.size() && i < 6; ++i) {
        gotoxy(70, 2 + static_cast<int>(i));
        std::cout << boonGodName(boons[i].god)[0] << ": " << boons[i].name.substr(0, 14);
    }
}

void UIManager::drawBoonSelectScreen(const std::array<Boon, 3>& choices,
                                      int selectedIndex, const Player& player) {
    clear();
    int midX = CONSOLE_WIDTH / 2;

    setColor(14);
    gotoxy(midX - 14, 2); std::cout << "===== Choose a Boon =====";
    setColor(8);
    gotoxy(midX - 17, 3); std::cout << "A god offers you a blessing...";

    for (int i = 0; i < 3; ++i) {
        int cardY = 6 + i * 10;
        bool sel = (i == selectedIndex);

        int godColor = 7;
        switch (choices[i].god) {
        case BoonGod::ZEUS:      godColor = 14; break;
        case BoonGod::POSEIDON:  godColor = 11; break;
        case BoonGod::ATHENA:    godColor = 10; break;
        case BoonGod::ARES:      godColor = 12; break;
        case BoonGod::ARTEMIS:   godColor = 10; break;
        case BoonGod::DIONYSUS:  godColor = 13; break;
        case BoonGod::APHRODITE: godColor = 13; break;
        case BoonGod::HERMES:    godColor = 9;  break;
        default: break;
        }

        if (sel) {
            setColor(14);
            gotoxy(midX - 22, cardY); std::cout << ">>";
        }

        setColor(godColor);
        gotoxy(midX - 18, cardY);
        std::cout << "[ " << boonGodName(choices[i].god) << " ]";

        const char* rarityStr = "???";
        int rarityColor = 8;
        switch (choices[i].rarity) {
        case BoonRarity::COMMON:    rarityStr = "Common";    rarityColor = 7;  break;
        case BoonRarity::RARE:      rarityStr = "Rare";      rarityColor = 9;  break;
        case BoonRarity::EPIC:      rarityStr = "Epic";      rarityColor = 13; break;
        case BoonRarity::LEGENDARY: rarityStr = "Legendary"; rarityColor = 14; break;
        }
        setColor(rarityColor);
        gotoxy(midX - 18, cardY + 1); std::cout << rarityStr;

        setColor(15);
        gotoxy(midX - 18, cardY + 2); std::cout << choices[i].name;

        setColor(8);
        gotoxy(midX - 18, cardY + 3); std::cout << choices[i].description;

        setColor(11);
        gotoxy(midX - 18, cardY + 4);
        if (choices[i].percentValue > 0)
            std::cout << "+" << static_cast<int>(choices[i].percentValue * 100) << "%";
        else if (choices[i].value > 0)
            std::cout << "+" << choices[i].value;
    }

    auto& boons = player.boons().activeBoons();
    setColor(14);
    gotoxy(70, 2); std::cout << "Your Boons:";
    for (size_t i = 0; i < boons.size(); ++i) {
        setColor(11);
        gotoxy(70, 3 + static_cast<int>(i));
        std::cout << boonGodName(boons[i].god)[0] << ": " << boons[i].name;
    }

    setColor(15);
    gotoxy(midX - 12, 36); std::cout << "UP/DOWN to choose, SPACE to confirm";

    resetColor();
    gotoxy(0, CONSOLE_HEIGHT - 1);
}

void UIManager::drawVictoryScreen() {
    clear();
    int midX = CONSOLE_WIDTH / 2;

    setColor(14);
    gotoxy(midX - 15, 8);  std::cout << "==============================";
    gotoxy(midX - 15, 10); std::cout << "                            ";
    gotoxy(midX - 8,  11); std::cout << "E S C A P E D";
    gotoxy(midX - 5,  12); std::cout << "The Underworld";
    gotoxy(midX - 15, 13); std::cout << "                            ";
    gotoxy(midX - 15, 14); std::cout << "==============================";

    setColor(8);
    gotoxy(midX - 5, 18); std::cout << "  /\\  ";
    gotoxy(midX - 5, 19); std::cout << " /  \\ ";
    gotoxy(midX - 5, 20); std::cout << "/ XX \\";
    gotoxy(midX - 5, 21); std::cout << "| /\\ |";
    gotoxy(midX - 5, 22); std::cout << "| || |";
    gotoxy(midX - 5, 23); std::cout << "/ || \\";

    setColor(10);
    gotoxy(midX - 14, 26); std::cout << "Zagreus has escaped the Underworld!";

    setColor(15);
    gotoxy(midX - 10, 28); std::cout << "R - Restart";
    gotoxy(midX - 10, 29); std::cout << "ESC - Exit";

    resetColor();
    gotoxy(0, CONSOLE_HEIGHT - 1);
}

void UIManager::drawDefeatScreen() {
    clear();
    int midX = CONSOLE_WIDTH / 2;

    setColor(12);
    gotoxy(midX - 8, 6);  std::cout << "  __   __";
    gotoxy(midX - 8, 7);  std::cout << "  \\ \\ / /";
    gotoxy(midX - 8, 8);  std::cout << "   \\ V / ";
    gotoxy(midX - 8, 9);  std::cout << "    \\ /  ";
    gotoxy(midX - 8, 10); std::cout << "     V   ";

    setColor(12);
    gotoxy(midX - 14, 12); std::cout << "============================";
    setColor(15);
    gotoxy(midX - 6,  14); std::cout << "THERE IS NO ESCAPE";
    setColor(12);
    gotoxy(midX - 14, 15); std::cout << "============================";

    setColor(8);
    gotoxy(midX - 2, 19); std::cout << " O ";
    gotoxy(midX - 2, 20); std::cout << "/|\\";
    gotoxy(midX - 2, 21); std::cout << "/ \\";

    setColor(15);
    gotoxy(midX - 10, 26); std::cout << "R - Try Again";
    gotoxy(midX - 10, 27); std::cout << "ESC - Exit";

    resetColor();
    gotoxy(0, CONSOLE_HEIGHT - 1);
}
