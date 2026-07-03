#pragma once
#include "Resource.h"

class Character {
protected:
    int m_hp;
    int m_maxHp;
    int m_x, m_y;

public:
    Character(int hp, int maxHp, int x, int y);
    virtual ~Character() = default;

    virtual void update() = 0;
    virtual void draw() const = 0;
    virtual void attack(Character& target) = 0;

    int hp()        const { return m_hp; }
    int maxHp()     const { return m_maxHp; }
    int x()         const { return m_x; }
    int y()         const { return m_y; }
    int id()        const { return m_id; }

    void setX(int nx) { m_x = nx; }
    void setY(int ny) { m_y = ny; }

    bool isAlive() const { return m_hp > 0; }

    void takeDamage(int dmg);
    bool inRange(const Character& other, int range) const;

private:
    int m_id;
    static int s_nextId;
};
