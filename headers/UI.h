#pragma once
#include "Global.h"

// Handles typing input for player name
class TextInput
{
private:
    string text;
    int maxLength;

public:
    TextInput(int max = 20);
    void handleInput(sf::Event& event);
    string getText() const;
    void clear();
};

// Generic menu system
class SimpleMenu
{
private:
    int selectedIndex;
    int itemCount;
    sf::Text* menuItems;
    sf::Text titleText;

public:
    SimpleMenu(float width, float height, int count, const string* labels, const sf::Font& font, string titleStr, float yStart);
    ~SimpleMenu();
    void moveUp();
    void moveDown();
    int getPressedItem() const;
    void reset();
    void draw(sf::RenderWindow& window);
};