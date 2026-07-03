#pragma once
#include "Resource.h"
#include <array>

struct Projectile {
    float x, y;
    float dx, dy;
    float speed;
    int damage;
    bool alive;
    bool isPlayerOwned; 

    Projectile() : x(0), y(0), dx(0), dy(0), speed(PROJECTILE_SPEED),
                   damage(0), alive(false), isPlayerOwned(false) {}
};

class ProjectileManager {
private:
    std::array<Projectile, PROJECTILE_MAX> m_pool;
    int m_activeCount;

public:
    ProjectileManager();

    void spawn(float x, float y, float dx, float dy, int damage, bool isPlayerOwned);
    void update();
    void clear();

    int count() const { return m_activeCount; }
    const std::array<Projectile, PROJECTILE_MAX>& pool() const { return m_pool; }

    template<typename F>
    void forEachActive(F&& func) const {
        for (int i = 0; i < m_activeCount; ++i) {
            if (m_pool[i].alive) func(m_pool[i], i);
        }
    }

    template<typename F>
    void forEachActiveMutable(F&& func) {
        for (int i = 0; i < m_activeCount; ++i) {
            if (m_pool[i].alive) func(m_pool[i], i);
        }
    }
    void destroy(int index);
};
