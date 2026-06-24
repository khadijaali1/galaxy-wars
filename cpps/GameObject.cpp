#include "../headers/GameObject.h"

GameObject::GameObject()
{
    active = true;
    x = 0; y = 0;
    width = 0; height = 0;
}

GameObject::~GameObject() {}

void GameObject::init(const sf::Texture& texture, float w, float h)
{
    sprite.setTexture(texture);
    width = w;
    height = h;
    sf::Vector2u texSize = texture.getSize();
    sprite.setScale(w / texSize.x, h / texSize.y);
}

void GameObject::setScale(float scaleX, float scaleY)
{
    sprite.setScale(scaleX, scaleY);
    sf::FloatRect bounds = sprite.getGlobalBounds();
    width = bounds.width;
    height = bounds.height;
}

void GameObject::setPosition(float newX, float newY)
{
    x = newX;
    y = newY;
    sprite.setPosition(x, y);
}

float GameObject::getX() const { return x; }
float GameObject::getY() const { return y; }
float GameObject::getWidth() const { return width; }
float GameObject::getHeight() const { return height; }
bool GameObject::isActive() const { return active; }
void GameObject::setActive(bool state) { active = state; }

void GameObject::draw(sf::RenderWindow& window)
{
    if (active)
    {
        sprite.setPosition(x, y);
        window.draw(sprite);
    }
}

GameObjectList::GameObjectList() { head = nullptr; }

// Clean up entire list
GameObjectList::~GameObjectList()
{
    Node* current = head;
    while (current != nullptr)
    {
        Node* nextNode = current->next;
        delete current->data;
        delete current;
        current = nextNode;
    }
}

void GameObjectList::add(GameObject* obj)
{
    Node* newNode = new Node();
    newNode->data = obj;
    newNode->next = head;
    head = newNode;
}

// Update all active objects and remove inactive ones
void GameObjectList::updateAll()
{
    Node* current = head;
    Node* previous = nullptr;

    while (current != nullptr)
    {
        current->data->update();

        if (!current->data->isActive())
        {
            Node* toDelete = current;
            if (previous == nullptr)
            {
                head = current->next;
                current = head;
            }
            else
            {
                previous->next = current->next;
                current = current->next;
            }
            delete toDelete->data;
            delete toDelete;
        }
        else
        {
            previous = current;
            current = current->next;
        }
    }
}

void GameObjectList::drawAll(sf::RenderWindow& window)
{
    Node* current = head;
    while (current != nullptr)
    {
        current->data->draw(window);
        current = current->next;
    }
}

Node* GameObjectList::getHead() { return head; }