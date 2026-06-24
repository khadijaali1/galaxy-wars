#include "../headers/Player.h"

Upgrade::Upgrade() : upgradeType(0), resourceCost(0), ready(false) {}
Upgrade::Upgrade(int type, int cost) : upgradeType(type), resourceCost(cost), ready(false) {}

bool Upgrade::operator==(int resourceCount) const
{
    return resourceCount >= resourceCost;
}

Upgrade& Upgrade::operator+=(int resources)
{
    if (resources >= resourceCost)
    {
        ready = true;
    }
    return *this;
}

void Upgrade::operator>>(Player& player)
{
    if (ready)
    {
        player += *this;
    }
}

Player::Player()
{
    hp = 100;
    score = 0;
    multiShot = false;
    shield = false;
    resourceCount = 0;
    hasPermanentMultishot = false;
    maxHP = 100;
    hpUpgraded = false;

    multishotUpgrade = Upgrade(1, 8);
    hpUpgrade = Upgrade(2, 10);
    showMultishotReady = false;
    showHPReady = false;
}

// Deep copy constructor implementation
Player::Player(const Player& other)
{
    hp = other.hp;
    score = other.score;
    multiShot = other.multiShot;
    shield = other.shield;
    resourceCount = other.resourceCount;
    hasPermanentMultishot = other.hasPermanentMultishot;
    maxHP = other.maxHP;
    hpUpgraded = other.hpUpgraded;

    multishotUpgrade = Upgrade(other.multishotUpgrade.upgradeType, other.multishotUpgrade.resourceCost);
    multishotUpgrade.ready = other.multishotUpgrade.ready;

    hpUpgrade = Upgrade(other.hpUpgrade.upgradeType, other.hpUpgrade.resourceCost);
    hpUpgrade.ready = other.hpUpgrade.ready;

    showMultishotReady = other.showMultishotReady;
    showHPReady = other.showHPReady;

    x = other.x;
    y = other.y;
    width = other.width;
    height = other.height;
    active = other.active;
    sprite = other.sprite;

    cout << "Player copy constructor called - Game state saved/loaded!" << endl;
}

void Player::update()
{
    float speed = 7.0f;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Left)) x -= speed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Right)) x += speed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Up)) y -= speed;
    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Down)) y += speed;

    if (x < 0) x = 0;
    if (x > WINDOW_WIDTH - width) x = WINDOW_WIDTH - width;
    if (y < 0) y = 0;
    if (y > WINDOW_HEIGHT - height) y = WINDOW_HEIGHT - height;
}

void Player::addScore(int s) { score += s; }
int Player::getScore() { return score; }
int Player::getHP() { return hp; }
void Player::activateShield() { shield = true; }
bool Player::hasMulti() { return multiShot; }
bool Player::hasShield() { return shield; }

void Player::takeDamage(int dmg)
{
    if (dmg < 0) throw GameException("Invalid damage value: cannot be negative");
    if (shield) { shield = false; return; }
    hp -= dmg;
    if (hp < 0) hp = 0;
}

void Player::repair(int amount)
{
    if (amount < 0) throw GameException("Invalid repair amount: cannot be negative");
    hp += amount;
    if (hp > maxHP) hp = maxHP;
}

bool Player::useMultiShot()
{
    if (!multiShot) return false;
    return true;
}

void Player::addResource()
{
    resourceCount++;
    if (!hasPermanentMultishot)
    {
        if (multishotUpgrade == resourceCount) showMultishotReady = true;
    }
    else if (!hpUpgraded)
    {
        if (hpUpgrade == resourceCount) showHPReady = true;
    }
}

void Player::operator+=(const Upgrade& upgrade)
{
    if (upgrade.upgradeType == 1 && upgrade.ready)
    {
        hasPermanentMultishot = true;
        multiShot = true;
        resourceCount = 0;
        showMultishotReady = false;
    }
    else if (upgrade.upgradeType == 2 && upgrade.ready)
    {
        maxHP = 120;
        hp = maxHP;
        resourceCount = 0;
        hpUpgraded = true;
        showHPReady = false;
    }
}

bool Player::isMultishotReady() const { return showMultishotReady; }
bool Player::isHPUpgradeReady() const { return showHPReady; }

void Player::activateUpgrade()
{
    if (!hasPermanentMultishot && showMultishotReady)
    {
        multishotUpgrade += resourceCount;
        if (multishotUpgrade.ready) *this += multishotUpgrade;
    }
    else if (hasPermanentMultishot && !hpUpgraded && showHPReady)
    {
        hpUpgrade += resourceCount;
        if (hpUpgrade.ready) *this += hpUpgrade;
    }
}

bool Player::hasPermanentMulti() const { return hasPermanentMultishot; }
int Player::getResourceCount() const { return resourceCount; }
int Player::getMaxHP() const { return maxHP; }

// Friend function implementation
void displayPlayerDebugInfo(const Player& p, sf::RenderWindow& window, const sf::Font& font)
{
    sf::Text debugText;
    debugText.setFont(font);
    debugText.setCharacterSize(16);
    debugText.setFillColor(sf::Color(0, 255, 0));

    string info = "=== DEBUG INFO ===\n";
    info += "HP: " + to_string(p.hp) + "/" + to_string(p.maxHP) + "\n";
    info += "Score: " + to_string(p.score) + "\n";
    info += "Resources: " + to_string(p.resourceCount) + "\n";
    info += "Multishot: " + string(p.multiShot ? "YES" : "NO") + "\n";
    info += "Shield: " + string(p.shield ? "YES" : "NO") + "\n";
    info += "Permanent Multi: " + string(p.hasPermanentMultishot ? "YES" : "NO") + "\n";
    info += "HP Upgraded: " + string(p.hpUpgraded ? "YES" : "NO") + "\n";
    info += "Multi Ready: " + string(p.showMultishotReady ? "YES" : "NO") + "\n";
    info += "HP Ready: " + string(p.showHPReady ? "YES" : "NO") + "\n";
    info += "Position: (" + to_string((int)p.x) + ", " + to_string((int)p.y) + ")";

    debugText.setString(info);
    debugText.setPosition(10, 100);

    sf::RectangleShape bg(sf::Vector2f(250, 220));
    bg.setPosition(5, 95);
    bg.setFillColor(sf::Color(0, 0, 0, 150));
    window.draw(bg);
    window.draw(debugText);
}