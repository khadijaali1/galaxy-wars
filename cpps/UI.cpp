#include "../headers/UI.h"

TextInput::TextInput(int max) : maxLength(max) {}

// Processes character input
void TextInput::handleInput(sf::Event& event)
{
    if (event.type == sf::Event::TextEntered)
    {
        if (event.text.unicode == 8) // Backspace handling
        {
            if (!text.empty())
            {
                text.pop_back();
            }
        }
        else if (event.text.unicode < 128 && event.text.unicode >= 32)
        {
            if (text.length() < maxLength)
            {
                text += static_cast<char>(event.text.unicode);
            }
        }
    }
}

string TextInput::getText() const { return text; }
void TextInput::clear() { text = ""; }

// Setup menu layout
SimpleMenu::SimpleMenu(float width, float height, int count, const string* labels, const sf::Font& font, string titleStr, float yStart)
{
    itemCount = count;
    selectedIndex = 0;
    menuItems = new sf::Text[itemCount];

    titleText.setFont(font);
    titleText.setString(titleStr);
    titleText.setCharacterSize(50);
    titleText.setFillColor(sf::Color::White);
    sf::FloatRect titleBounds = titleText.getLocalBounds();
    titleText.setPosition(width / 2 - titleBounds.width / 2, yStart);

    for (int i = 0; i < itemCount; i++)
    {
        menuItems[i].setFont(font);
        menuItems[i].setString(labels[i]);
        menuItems[i].setCharacterSize(30);
        sf::FloatRect bounds = menuItems[i].getLocalBounds();
        menuItems[i].setPosition(width / 2 - bounds.width / 2, yStart + 80 + (i * 50));
    }
}

SimpleMenu::~SimpleMenu()
{
    delete[] menuItems;
}

void SimpleMenu::moveUp()
{
    selectedIndex--;
    if (selectedIndex < 0) selectedIndex = itemCount - 1;
}

void SimpleMenu::moveDown()
{
    selectedIndex++;
    if (selectedIndex >= itemCount) selectedIndex = 0;
}

int SimpleMenu::getPressedItem() const
{
    return selectedIndex;
}

void SimpleMenu::reset()
{
    selectedIndex = 0;
}

// Render menu with highlighted selection
void SimpleMenu::draw(sf::RenderWindow& window)
{
    window.draw(titleText);
    for (int i = 0; i < itemCount; i++)
    {
        if (i == selectedIndex)
        {
            menuItems[i].setFillColor(sf::Color(239, 84, 13, 255));
        }
        else
        {
            menuItems[i].setFillColor(sf::Color(255, 255, 255, 150));
        }
        window.draw(menuItems[i]);
    }
}