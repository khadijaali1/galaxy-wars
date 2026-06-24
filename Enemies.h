#pragma once
#include "GameObject.h"

// Base class for standard enemies
class Enemy : public GameObject
{
protected:
    float speed;
    int hp;
public:
    Enemy();
    void setSpeed(float s);
    void takeDamage();
    virtual void update() override;
    int getHP();
};

class SimpleEnemy : public Enemy
{
public:
    SimpleEnemy();
};

class PatternEnemy : public Enemy
{
    float timeAlive;
    float startX;
public:
    PatternEnemy(float sx);
    void update() override;
};

class Asteroid : public Enemy
{
private:
    float rotationSpeed;
public:
    Asteroid();
    void update() override;
    void draw(sf::RenderWindow& window) override;
};

// Boss logic
class Boss : public Enemy
{
private:
    bool movingRight;
    int shootTimer;
public:
    Boss();
    void update() override;
    bool readyToShoot();
};