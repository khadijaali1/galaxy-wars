#pragma once
#include "Global.h"
#include "Exceptions.h"
#include "ScoreManager.h"
#include "UI.h"
#include "GameObject.h"
#include "Entities.h"
#include "Player.h"
#include "Enemies.h"

// Core singleton class that manages game state
class Game
{
private:
    sf::RenderWindow window;
    Player* player;

    GameObjectList enemies;
    GameObjectList bullets;
    GameObjectList enemyBullets;
    GameObjectList powerups;
    GameObjectList resources;

    sf::Texture texBackground;
    sf::Sprite sprBackground;

    sf::Texture texPlayer, texSimple, texPattern, texAsteroid, texBullet;
    sf::Texture texBoss, texEnemyBullet;
    sf::Texture texPowerupMulti, texPowerupShield, texPowerupRepair;
    sf::Texture texResource;

    sf::Music bgMusic;
    sf::SoundBuffer shootBuffer;
    sf::Sound shootSound;

    sf::Font font;
    sf::Text uiText;
    sf::Text levelText;
    sf::Text levelInfoText;

    SimpleMenu* mainMenu;
    SimpleMenu* pauseMenu;

    int gameState;

    int enemyTimer;
    int powerupTimer;
    bool gameOver;

    int currentLevel;
    int level2Score;
    int level3Score;
    int levelBossScore;
    int enemySpawnInterval;
    int fireCooldown;
    int fireIntervalFrames;
    int doubleFireTimer;
    int resourceTimer;
    int levelTransitionTimer;

    sf::RectangleShape flashRect;
    int flashTimer;

    ScoreManager* scoreManager;
    TextInput* nameInput;
    time_t gameStartTime;
    int gameTimeSeconds;
    bool showScoreboard;
    int scoreboardScroll;
    sf::Text namePromptText;
    sf::Text nameInputText;
    sf::Text saveScoreText;
    bool scoreSaved;

    int gameOverSelection;
    bool showNameInput;
    sf::Text gameOverButtonText[3];

    bool showDebugInfo;

    Player* savedPlayerState;
    bool hasSavedGame;
    int savedLevel;
    int savedEnemyTimer;
    int savedPowerupTimer;
    int savedResourceTimer;

    static Game* instance;
    static int instanceCount;

    Game();
    void loadTextureOrColor(sf::Texture& tex, string path, int w, int h, sf::Color col);
    void triggerFlash(sf::Color color);
    void handleInput();
    void handleMenuInput(sf::Event& e);
    void handleScoreboardInput(sf::Event& e);
    void handleMainMenuInput(sf::Event& e);
    void processMainMenuSelection();
    void handleGameOverInput(sf::Event& e);
    void handleNameInput(sf::Event& e);
    void savePlayerScore();
    void handleGameOverMenuInput(sf::Event& e);
    void processGameOverSelection();
    void handlePauseInput(sf::Event& e);
    void handlePauseMenuInput(sf::Event& e);
    void processPauseMenuSelection();
    void handleGameplayInput(sf::Event& e);
    void handleGameplayKeys();
    void checkCollisions();
    void checkPlayerEnemyCollisions();
    void checkBulletEnemyCollisions();
    void checkPlayerPowerupCollisions();
    void checkPlayerResourceCollisions();
    void handleAllCollisions();
    void spawnManager();
    void updateLevel();
    void update();
    void render();
    void renderScoreboard();
    void renderMainMenu();
    void renderGameOverTitle();
    void renderNameInputScreen();
    void renderGameOverButtons();
    void renderGameplay();
    void returnToMainMenu();
    void startNewGame();
    void loadGame();
    void saveGame();
    void spawnBullet(float x, float y);
    void spawnEnemyBullet(float x, float y, float vx, float vy);
    void spawnEnemies();
    void spawnPowerups();
    void spawnResources();
    Enemy* createEnemyForLevel(int enemyType, float spawnX);
    void applyAsteroidScaling(Enemy* e);

public:
    ~Game();
    static Game* getInstance();
    static void destroyInstance();
    static int getInstanceCount();
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    void run();
};