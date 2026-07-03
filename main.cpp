#include "GameManager.h"
#include <windows.h>

int main() {
    SetConsoleOutputCP(CP_UTF8);

    GameManager game;
    game.run();

    return 0;
}
