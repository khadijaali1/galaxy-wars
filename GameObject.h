#pragma once
#include "Global.h"

// Base class for all game entities
class GameObject
{
protected:
    sf::Sprite sprite;
    float x, y;
    float width, height;
    bool active;

public:
    GameObject();
    virtual ~GameObject();
    void init(const sf::Texture& texture, float w, float h);
    void setScale(float scaleX, float scaleY);
    void setPosition(float newX, float newY);
    float getX() const;
    float getY() const;
    float getWidth() const;
    float getHeight() const;
    bool isActive() const;
    void setActive(bool state);
    virtual void update() = 0;
    virtual void draw(sf::RenderWindow& window);
};

// Node for custom linked list
struct Node
{
    GameObject* data;
    Node* next;
};

// Custom linked list manager
class GameObjectList
{
private:
    Node* head;

public:
    GameObjectList();
    ~GameObjectList();
    void add(GameObject* obj);
    void updateAll();
    void drawAll(sf::RenderWindow& window);
    Node* getHead();
};