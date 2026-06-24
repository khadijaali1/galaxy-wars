#pragma once
#include "GameObject.h"

// Player's bullet
class Bullet : public GameObject
{
public:
    void update() override;
};

// Boss projectile
class EnemyBullet : public GameObject
{
private:
    float vx, vy;
public:
    EnemyBullet();
    void setVelocity(float velX, float velY);
    void update() override;
};

// Powerups dropped by enemies
class PowerUp : public GameObject
{
public:
    int type;
    void update() override;
};

// Resource pickups
class Resource : public GameObject
{
public:
    void update() override;
};