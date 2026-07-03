#include "Character.h"
#include <algorithm>

int Character::s_nextId = 0;

Character::Character(int hp, int maxHp, int x, int y)
    : m_hp(hp), m_maxHp(maxHp),
      m_x(x), m_y(y),
      m_id(s_nextId++)
{}

void Character::takeDamage(int dmg) {
    m_hp -= dmg;
    if (m_hp < 0) m_hp = 0;
}

bool Character::inRange(const Character& other, int range) const {
    int dx = std::abs(m_x - other.m_x);
    return dx <= range;
}
