#pragma once
#include <string>
#include "Resource.h"

class Character;

class Skill {
protected:
    std::string m_name;
    int m_damage;

public:
    Skill(std::string name, int dmg);
    virtual ~Skill() = default;

    virtual void use(Character& user, Character& target) = 0;

    const std::string& name() const { return m_name; }
    int damage()        const { return m_damage; }
};

class NormalSlash final : public Skill {
public:
    NormalSlash();
    void use(Character& user, Character& target) override;
};

class HeavySlash final : public Skill {
public:
    HeavySlash();
    void use(Character& user, Character& target) override;
};
