#include "Projectile.h"
#include <algorithm>

ProjectileManager::ProjectileManager()
    : m_activeCount(0)
{}

void ProjectileManager::spawn(float x, float y, float dx, float dy, int damage, bool isPlayerOwned) {
    if (m_activeCount >= PROJECTILE_MAX) return;

    auto& p = m_pool[m_activeCount++];
    p.x = x;
    p.y = y;
    p.dx = dx;
    p.dy = dy;
    p.speed = PROJECTILE_SPEED;
    p.damage = damage;
    p.alive = true;
    p.isPlayerOwned = isPlayerOwned;
}

void ProjectileManager::update() {
    for (int i = 0; i < m_activeCount; ++i) {
        auto& p = m_pool[i];
        if (!p.alive) continue;

        p.x += p.dx * p.speed;
        p.y += p.dy * p.speed;

        if (p.x < -2 || p.x > CONSOLE_WIDTH + 2 ||
            p.y < -2 || p.y > CONSOLE_HEIGHT + 2) {
            p.alive = false;
        }
    }

    int write = 0;
    for (int read = 0; read < m_activeCount; ++read) {
        if (m_pool[read].alive) {
            if (write != read) m_pool[write] = m_pool[read];
            ++write;
        }
    }
    m_activeCount = write;
}

void ProjectileManager::clear() {
    m_activeCount = 0;
}

void ProjectileManager::destroy(int index) {
    if (index >= 0 && index < m_activeCount) {
        m_pool[index].alive = false;
    }
}
