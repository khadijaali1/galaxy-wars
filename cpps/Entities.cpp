#include "../headers/Entities.h"

void Bullet::update()
{
    y -= 12.0f; // Move up
    if (y < -50) active = false;
}

EnemyBullet::EnemyBullet()
{
    vx = 0; vy = 0;
}

void EnemyBullet::setVelocity(float velX, float velY)
{
    vx = velX;
    vy = velY;
}

void EnemyBullet::update()
{
    x += vx;
    y += vy;
    if (y > WINDOW_HEIGHT) active = false;
}

void PowerUp::update()
{
    y += 3.0f; // Fall down
    if (y > WINDOW_HEIGHT) active = false;
}

void Resource::update()
{
    y += 3.0f; // Fall down
    if (y > WINDOW_HEIGHT) active = false;
}