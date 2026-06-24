#pragma once
#include "GameObject.h"
#include "Exceptions.h"

class Player;

// Handles upgrade purchase logic
class Upgrade
{
public:
    int upgradeType;
    int resourceCost;
    bool ready;

    Upgrade();
    Upgrade(int type, int cost);
    bool operator==(int resourceCount) const;
    Upgrade& operator+=(int resources);
    void operator>>(Player& player);
};

// Player class
class Player : public GameObject
{
private:
    int hp, score;
    bool multiShot, shield;
    int resourceCount;
    bool hasPermanentMultishot;
    int maxHP;
    bool hpUpgraded;

    Upgrade multishotUpgrade;
    Upgrade hpUpgrade;
    bool showMultishotReady;
    bool showHPReady;

public:
    Player();
    Player(const Player& other); // Deep copy for save system
    void update() override;
    void addScore(int s);
    int getScore();
    int getHP();
    void activateShield();
    bool hasMulti();
    bool hasShield();
    void takeDamage(int dmg);
    void repair(int amount);
    bool useMultiShot();
    void addResource();
    void operator+=(const Upgrade& upgrade);
    bool isMultishotReady() const;
    bool isHPUpgradeReady() const;
    void activateUpgrade();
    bool hasPermanentMulti() const;
    int getResourceCount() const;
    int getMaxHP() const;

    friend void displayPlayerDebugInfo(const Player& p, sf::RenderWindow& window, const sf::Font& font);
};

void displayPlayerDebugInfo(const Player& p, sf::RenderWindow& window, const sf::Font& font);