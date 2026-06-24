#include "../headers/Enemies.h"

Enemy::Enemy() { speed = 2.0f; hp = 1; }
void Enemy::setSpeed(float s) { speed = s; }
void Enemy::takeDamage()
{
    hp--;
    if (hp <= 0) active = false;
}
void Enemy::update()
{
    y += speed;
    if (y > WINDOW_HEIGHT) active = false;
}
int Enemy::getHP() { return hp; }

SimpleEnemy::SimpleEnemy() { speed = 3.5f; }

PatternEnemy::PatternEnemy(float sx) { startX = sx; timeAlive = 0; speed = 2.0f; }
void PatternEnemy::update()
{
    timeAlive += 0.05f;
    y += speed;
    x = startX + std::sin(timeAlive) * 120.0f;
    if (x < 0) x = 0;
    if (x > WINDOW_WIDTH - width) x = WINDOW_WIDTH - width;
    if (y > WINDOW_HEIGHT) active = false;
}

Asteroid::Asteroid()
{
    hp = 4;
    speed = 5.0f;
    rotationSpeed = (float)((rand() % 10) - 5);
    if (rotationSpeed == 0) rotationSpeed = 1;
}
void Asteroid::update()
{
    y += speed;
    sprite.rotate(rotationSpeed);
    if (y > WINDOW_HEIGHT) active = false;
}
void Asteroid::draw(sf::RenderWindow& window)
{
    if (active)
    {
        sf::Vector2u texSize = sprite.getTexture()->getSize();
        sprite.setOrigin(texSize.x / 2.0f, texSize.y / 2.0f);
        sprite.setPosition(x + width / 2.0f, y + height / 2.0f);
        window.draw(sprite);
    }
}

Boss::Boss()
{
    hp = 12;
    speed = 6.0f;
    movingRight = true;
    shootTimer = 0;
}
void Boss::update()
{
    if (y < 50)
    {
        y += 2.0f;
    }
    else
    {
        if (movingRight)
        {
            x += speed;
            if (x > WINDOW_WIDTH - width) movingRight = false;
        }
        else
        {
            x -= speed;
            if (x < 0) movingRight = true;
        }
    }
}
bool Boss::readyToShoot()
{
    shootTimer++;
    if (shootTimer > 60)
    {
        shootTimer = 0;
        return true;
    }
    return false;
}