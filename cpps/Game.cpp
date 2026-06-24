#include "../headers/Game.h"

// STATIC MEMBER INITIALIZATION
Game* Game::instance = nullptr;
int Game::instanceCount = 0;

Game::Game()
{
    instanceCount++;
    window.create(sf::VideoMode(WINDOW_WIDTH, WINDOW_HEIGHT), "Galaxy Wars 1280x720");
    window.setFramerateLimit(60);

    loadTextureOrColor(texBackground, "./Assets/Backgrounds/space.png", WINDOW_WIDTH, WINDOW_HEIGHT, sf::Color::Black);
    sprBackground.setTexture(texBackground);
    sf::Vector2u bgSize = texBackground.getSize();
    sprBackground.setScale((float)WINDOW_WIDTH / bgSize.x, (float)WINDOW_HEIGHT / bgSize.y);

    if (!bgMusic.openFromFile("./Assets/Sounds/bg.ogg"))
    {
        cout << "WARNING: Could not load bg.ogg" << endl;
    }
    else
    {
        bgMusic.setLoop(true);
        bgMusic.setVolume(35);
        bgMusic.play();
    }

    if (!shootBuffer.loadFromFile("./Assets/Sounds/shoot.ogg"))
    {
        cout << "WARNING: Could not load shoot.ogg" << endl;
    }
    else
    {
        shootSound.setBuffer(shootBuffer);
        shootSound.setVolume(60);
    }

    if (!font.loadFromFile("./Assets/Fonts/retro.ttf")) {}

    string mainLabels[4] = { "New Game", "Resume Game", "View Highscores", "Exit" };
    mainMenu = new SimpleMenu(WINDOW_WIDTH, WINDOW_HEIGHT, 4, mainLabels, font, "GALAXY WARS", 220);

    string pauseLabels[3] = { "Resume", "Save & Exit", "Restart" };
    pauseMenu = new SimpleMenu(WINDOW_WIDTH, WINDOW_HEIGHT, 3, pauseLabels, font, "PAUSED", 230);

    uiText.setFont(font);
    uiText.setCharacterSize(24);
    uiText.setFillColor(sf::Color::White);

    levelText.setFont(font);
    levelText.setCharacterSize(40);
    levelText.setFillColor(sf::Color::Yellow);
    levelText.setString("");
    levelTransitionTimer = 0;

    levelInfoText.setFont(font);
    levelInfoText.setCharacterSize(24);
    levelInfoText.setFillColor(sf::Color::Green);

    gameState = 0;

    try
    {
        scoreManager = new ScoreManager("highscores.txt");
    }
    catch (FileException& e)
    {
        cout << "File Error: " << e.getMessage() << endl;
        scoreManager = new ScoreManager("highscores.txt");
    }

    nameInput = new TextInput(20);
    gameStartTime = 0;
    gameTimeSeconds = 0;
    showScoreboard = false;
    scoreboardScroll = 0;
    scoreSaved = false;

    flashRect.setSize(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    flashTimer = 0;

    gameOverSelection = 0;
    showNameInput = false;
    showDebugInfo = false;

    savedPlayerState = nullptr;
    hasSavedGame = false;
    savedLevel = 1;
    savedEnemyTimer = 0;
    savedPowerupTimer = 0;
    savedResourceTimer = 0;

    string buttonLabels[3] = { "Save Score", "Restart", "Main Menu" };
    for (int i = 0; i < 3; i++)
    {
        gameOverButtonText[i].setFont(font);
        gameOverButtonText[i].setString(buttonLabels[i]);
        gameOverButtonText[i].setCharacterSize(32);
        gameOverButtonText[i].setFillColor(sf::Color::White);
        sf::FloatRect textBounds = gameOverButtonText[i].getLocalBounds();
        gameOverButtonText[i].setPosition(WINDOW_WIDTH / 2 - textBounds.width / 2, WINDOW_HEIGHT / 2 + 20 + (i * 55));
    }

    namePromptText.setFont(font);
    namePromptText.setCharacterSize(30);
    namePromptText.setFillColor(sf::Color::White);
    namePromptText.setString("Enter Your Name:");

    nameInputText.setFont(font);
    nameInputText.setCharacterSize(30);
    nameInputText.setFillColor(sf::Color::Yellow);

    saveScoreText.setFont(font);
    saveScoreText.setCharacterSize(25);
    saveScoreText.setFillColor(sf::Color::Green);
    saveScoreText.setString("Press ENTER to save | ESC to skip");

    try
    {
        loadTextureOrColor(texPlayer, "./Assets/Sprites/player.png", 40, 40, sf::Color::Green);
        loadTextureOrColor(texSimple, "./Assets/Sprites/basic enemy.png", 30, 30, sf::Color::Red);
        loadTextureOrColor(texPattern, "./Assets/Sprites/moving enemy.png", 30, 30, sf::Color::Magenta);
        loadTextureOrColor(texAsteroid, "./Assets/Sprites/asteroid.png", 35, 35, sf::Color(100, 100, 100));
        loadTextureOrColor(texBullet, "./Assets/Sprites/bullet.png", 5, 10, sf::Color::Yellow);
        loadTextureOrColor(texBoss, "./Assets/Sprites/boss.png", 80, 80, sf::Color::White);
        loadTextureOrColor(texEnemyBullet, "./Assets/Sprites/enemy_bullet.png", 10, 20, sf::Color::Red);
        loadTextureOrColor(texPowerupMulti, "./Assets/Sprites/multi.png", 20, 20, sf::Color::Cyan);
        loadTextureOrColor(texPowerupShield, "./Assets/Sprites/shield.png", 20, 20, sf::Color::Blue);
        loadTextureOrColor(texPowerupRepair, "./Assets/Sprites/repair.png", 20, 20, sf::Color(255, 165, 0));
        loadTextureOrColor(texResource, "./Assets/Sprites/resource.png", 20, 20, sf::Color::White);
    }
    catch (GameException& e)
    {
        cout << "Texture Loading Error: " << e.getMessage() << endl;
    }

    player = new Player();
    player->init(texPlayer, 40, 40);
    player->setPosition((WINDOW_WIDTH / 2) - 20, WINDOW_HEIGHT - 100);

    enemyTimer = 0;
    powerupTimer = 0;
    gameOver = false;

    currentLevel = 1;
    level2Score = 100;
    level3Score = 250;
    levelBossScore = 500;
    enemySpawnInterval = 60;
    fireCooldown = 0;
    fireIntervalFrames = 20;
    doubleFireTimer = 0;
    resourceTimer = 0;
}

Game::~Game()
{
    delete player;
    delete mainMenu;
    delete pauseMenu;
    delete scoreManager;
    delete nameInput;
    if (savedPlayerState != nullptr)
    {
        delete savedPlayerState;
    }
}

Game* Game::getInstance()
{
    if (instance == nullptr)
    {
        instance = new Game();
        cout << "Game instance created. Total creation attempts: " << instanceCount << endl;
    }
    else
    {
        cout << "Game instance already exists! Cannot create multiple windows." << endl;
    }
    return instance;
}

void Game::destroyInstance()
{
    if (instance != nullptr)
    {
        delete instance;
        instance = nullptr;
        cout << "Game instance destroyed." << endl;
    }
}

int Game::getInstanceCount()
{
    return instanceCount;
}

void Game::loadTextureOrColor(sf::Texture& tex, string path, int w, int h, sf::Color col)
{
    if (w <= 0 || h <= 0)
    {
        throw GameException("Invalid texture dimensions: width and height must be positive");
    }

    if (!tex.loadFromFile(path))
    {
        sf::Image img;
        img.create(w, h, col);
        tex.loadFromImage(img);
        cout << "WARNING: Could not load " << path << ". Using color fallback." << endl;
    }
}

void Game::triggerFlash(sf::Color color)
{
    flashTimer = 15;
    flashRect.setFillColor(color);
}

void Game::handleMenuInput(sf::Event& e)
{
    if (showScoreboard)
    {
        handleScoreboardInput(e);
    }
    else
    {
        handleMainMenuInput(e);
    }
}

void Game::handleScoreboardInput(sf::Event& e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Escape)
        {
            showScoreboard = false;
            scoreboardScroll = 0;
        }
        else if (e.key.code == sf::Keyboard::Up)
        {
            if (scoreboardScroll > 0) scoreboardScroll--;
        }
        else if (e.key.code == sf::Keyboard::Down)
        {
            if (scoreboardScroll < scoreManager->getScoreCount() - 10)
            {
                scoreboardScroll++;
            }
        }
    }
}

void Game::handleMainMenuInput(sf::Event& e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Up)
        {
            mainMenu->moveUp();
        }
        else if (e.key.code == sf::Keyboard::Down)
        {
            mainMenu->moveDown();
        }
        else if (e.key.code == sf::Keyboard::Enter)
        {
            processMainMenuSelection();
        }
    }
}

void Game::processMainMenuSelection()
{
    int sel = mainMenu->getPressedItem();
    if (sel == 0)
    {
        startNewGame();
    }
    else if (sel == 1)
    {
        if (hasSavedGame)
        {
            loadGame();
            gameState = 1;
            bgMusic.play();
        }
    }
    else if (sel == 2)
    {
        showScoreboard = true;
        scoreboardScroll = 0;
    }
    else if (sel == 3)
    {
        window.close();
    }
}

void Game::handleGameOverInput(sf::Event& e)
{
    if (showNameInput)
    {
        handleNameInput(e);
    }
    else
    {
        handleGameOverMenuInput(e);
    }
}

void Game::handleNameInput(sf::Event& e)
{
    nameInput->handleInput(e);
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Enter)
        {
            savePlayerScore();
        }
        else if (e.key.code == sf::Keyboard::Escape)
        {
            showNameInput = false;
            nameInput->clear();
        }
    }
}

void Game::savePlayerScore()
{
    string name = nameInput->getText();
    if (name.empty()) name = "Player";

    try
    {
        scoreManager->addScore(name.c_str(), player->getScore(), gameTimeSeconds);
        scoreSaved = true;
        showNameInput = false;
    }
    catch (GameException& ex)
    {
        cout << "Invalid Score Data: " << ex.getMessage() << endl;
        scoreSaved = true;
        showNameInput = false;
    }
    catch (FileException& ex)
    {
        cout << "Error saving score: " << ex.getMessage() << endl;
        scoreSaved = true;
        showNameInput = false;
    }
}

void Game::handleGameOverMenuInput(sf::Event& e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Up)
        {
            gameOverSelection--;
            if (gameOverSelection < 0) gameOverSelection = 2;
        }
        else if (e.key.code == sf::Keyboard::Down)
        {
            gameOverSelection++;
            if (gameOverSelection > 2) gameOverSelection = 0;
        }
        else if (e.key.code == sf::Keyboard::Enter)
        {
            processGameOverSelection();
        }
    }
}

void Game::processGameOverSelection()
{
    if (gameOverSelection == 0 && !scoreSaved)
    {
        showNameInput = true;
        nameInput->clear();
    }
    else if (gameOverSelection == 1)
    {
        startNewGame();
    }
    else if (gameOverSelection == 2)
    {
        returnToMainMenu();
    }
}

void Game::handlePauseInput(sf::Event& e)
{
    handlePauseMenuInput(e);
}

void Game::handlePauseMenuInput(sf::Event& e)
{
    if (e.type == sf::Event::KeyPressed)
    {
        if (e.key.code == sf::Keyboard::Up)
        {
            pauseMenu->moveUp();
        }
        else if (e.key.code == sf::Keyboard::Down)
        {
            pauseMenu->moveDown();
        }
        else if (e.key.code == sf::Keyboard::Enter)
        {
            processPauseMenuSelection();
        }
        else if (e.key.code == sf::Keyboard::Escape)
        {
            gameState = 1;
            bgMusic.play();
        }
    }
}

void Game::processPauseMenuSelection()
{
    int sel = pauseMenu->getPressedItem();
    if (sel == 0)
    {
        gameState = 1;
        bgMusic.play();
    }
    else if (sel == 1)
    {
        saveGame();
        returnToMainMenu();
    }
    else if (sel == 2)
    {
        startNewGame();
    }
}

void Game::handleGameplayInput(sf::Event& e)
{
    if (!gameOver && e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
    {
        gameState = 2;
        bgMusic.pause();
        pauseMenu->reset();
    }
    if (gameOver && scoreSaved && e.type == sf::Event::KeyPressed && e.key.code == sf::Keyboard::Escape)
    {
        returnToMainMenu();
    }
}

void Game::handleGameplayKeys()
{
    if (gameState != 1 || gameOver) return;

    if (sf::Keyboard::isKeyPressed(sf::Keyboard::Space))
    {
        if (fireCooldown >= fireIntervalFrames)
        {
            spawnBullet(player->getX() + player->getWidth() / 2 - 2.5f, player->getY());
            if (player->useMultiShot())
            {
                spawnBullet(player->getX(), player->getY());
                spawnBullet(player->getX() + player->getWidth(), player->getY());
            }
            shootSound.play();
            fireCooldown = 0;
        }
    }

    static bool uKeyWasPressed = false;
    bool uKeyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::U);
    if (uKeyPressed && !uKeyWasPressed)
    {
        player->activateUpgrade();
    }
    uKeyWasPressed = uKeyPressed;

    static bool dKeyWasPressed = false;
    bool dKeyPressed = sf::Keyboard::isKeyPressed(sf::Keyboard::D);
    if (dKeyPressed && !dKeyWasPressed)
    {
        showDebugInfo = !showDebugInfo;
    }
    dKeyWasPressed = dKeyPressed;
}

void Game::checkCollisions()
{
    handleAllCollisions();
}

void Game::checkPlayerEnemyCollisions()
{
    Node* enNode = enemies.getHead();
    while (enNode != nullptr)
    {
        Enemy* en = (Enemy*)enNode->data;
        if (checkCollision(player->getX(), player->getY(), player->getWidth(), player->getHeight(), en->getX(), en->getY(), en->getWidth(), en->getHeight()))
        {
            try
            {
                player->takeDamage(20);
            }
            catch (GameException& e)
            {
                cout << "Damage Error: " << e.getMessage() << endl;
            }
            en->setActive(false);
            if (player->getHP() <= 0)
            {
                gameOver = true;
                bgMusic.pause();
            }
        }
        enNode = enNode->next;
    }
}

void Game::checkBulletEnemyCollisions()
{
    Node* enNode = enemies.getHead();
    while (enNode != nullptr)
    {
        Enemy* en = (Enemy*)enNode->data;
        Node* bulNode = bullets.getHead();
        while (bulNode != nullptr)
        {
            Bullet* bul = (Bullet*)bulNode->data;
            if (bul->isActive() && en->isActive())
            {
                if (checkCollision(bul->getX(), bul->getY(), bul->getWidth(), bul->getHeight(), en->getX(), en->getY(), en->getWidth(), en->getHeight()))
                {
                    bul->setActive(false);
                    en->takeDamage();
                    if (!en->isActive())
                    {
                        player->addScore(10);
                        if (currentLevel == 4)
                        {
                            Boss* boss = dynamic_cast<Boss*>(en);
                            if (boss != nullptr)
                            {
                                currentLevel = 5;
                                levelText.setString("WAVE RESUMED!");
                                levelText.setFillColor(sf::Color::Yellow);
                                levelTransitionTimer = 180;
                                levelText.setPosition(WINDOW_WIDTH / 2 - levelText.getLocalBounds().width / 2, WINDOW_HEIGHT / 2);
                            }
                        }
                    }
                }
            }
            bulNode = bulNode->next;
        }

        if (currentLevel == 4 && en->isActive())
        {
            Boss* boss = dynamic_cast<Boss*>(en);
            if (boss != nullptr)
            {
                if (boss->readyToShoot())
                {
                    spawnEnemyBullet(boss->getX() + boss->getWidth() / 2, boss->getY() + boss->getHeight(), 0, 12);
                    spawnEnemyBullet(boss->getX() + boss->getWidth() / 2, boss->getY() + boss->getHeight(), -4, 12);
                    spawnEnemyBullet(boss->getX() + boss->getWidth() / 2, boss->getY() + boss->getHeight(), 4, 12);
                }
            }
        }
        enNode = enNode->next;
    }
}

void Game::checkPlayerPowerupCollisions()
{
    Node* pNode = powerups.getHead();
    while (pNode != nullptr)
    {
        PowerUp* p = (PowerUp*)pNode->data;
        if (checkCollision(player->getX(), player->getY(), player->getWidth(), player->getHeight(), p->getX(), p->getY(), p->getWidth(), p->getHeight()))
        {
            try
            {
                if (p->type == 0)
                {
                    doubleFireTimer = 600;
                    fireIntervalFrames = 10;
                    triggerFlash(sf::Color(255, 255, 0, 150));
                }
                else if (p->type == 1)
                {
                    player->activateShield();
                    triggerFlash(sf::Color(0, 0, 255, 150));
                }
                else if (p->type == 2)
                {
                    player->repair(30);
                    triggerFlash(sf::Color(255, 255, 255, 150));
                }
            }
            catch (GameException& e)
            {
                cout << "Power-up Error: " << e.getMessage() << endl;
            }
            p->setActive(false);
        }
        pNode = pNode->next;
    }
}

void Game::checkPlayerResourceCollisions()
{
    Node* rNode = resources.getHead();
    while (rNode != nullptr)
    {
        Resource* r = (Resource*)rNode->data;
        if (checkCollision(player->getX(), player->getY(), player->getWidth(), player->getHeight(), r->getX(), r->getY(), r->getWidth(), r->getHeight()))
        {
            player->addResource();
            r->setActive(false);
        }
        rNode = rNode->next;
    }
}

void Game::handleAllCollisions()
{
    checkPlayerEnemyCollisions();
    checkBulletEnemyCollisions();
    // Recheck enemy bullets which was missing from decomposition
    Node* ebNode = enemyBullets.getHead();
    while (ebNode != nullptr)
    {
        EnemyBullet* eb = (EnemyBullet*)ebNode->data;
        if (eb->isActive())
        {
            if (checkCollision(player->getX(), player->getY(), player->getWidth(), player->getHeight(), eb->getX(), eb->getY(), eb->getWidth(), eb->getHeight()))
            {
                eb->setActive(false);
                try
                {
                    player->takeDamage(10);
                }
                catch (GameException& e)
                {
                    cout << "Damage Error: " << e.getMessage() << endl;
                }
                if (player->getHP() <= 0)
                {
                    gameOver = true;
                    bgMusic.pause();
                }
            }
        }
        ebNode = ebNode->next;
    }
    checkPlayerPowerupCollisions();
    checkPlayerResourceCollisions();
}

void Game::spawnManager()
{
    if (currentLevel == 4)
    {
        if (enemies.getHead() == nullptr)
        {
            Boss* boss = new Boss();
            boss->init(texBoss, 80, 80);
            boss->setPosition(WINDOW_WIDTH / 2 - 40, -100);
            enemies.add(boss);
        }
    }
    else
    {
        spawnEnemies();
    }
    spawnPowerups();
    spawnResources();
}

Enemy* Game::createEnemyForLevel(int enemyType, float spawnX)
{
    Enemy* e = nullptr;
    float speedMult = (currentLevel >= 2) ? 1.5f : 1.0f;

    if (currentLevel == 1 || currentLevel == 2)
    {
        if (enemyType < 8)
        {
            e = new SimpleEnemy();
            e->init(texSimple, 30, 30);
            e->setSpeed(3.5f * speedMult);
        }
        else
        {
            e = new Asteroid();
            e->init(texAsteroid, 40, 40);
            e->setSpeed(5.0f * speedMult);
        }
    }
    else
    {
        if (enemyType < 5)
        {
            e = new SimpleEnemy();
            e->init(texSimple, 30, 30);
            e->setSpeed(3.5f * speedMult);
        }
        else if (enemyType < 8)
        {
            e = new PatternEnemy(spawnX);
            e->init(texPattern, 35, 35);
            e->setSpeed(2.0f * speedMult);
        }
        else
        {
            e = new Asteroid();
            e->init(texAsteroid, 40, 40);
            e->setSpeed(5.0f * speedMult);
        }
    }
    return e;
}

void Game::applyAsteroidScaling(Enemy* e)
{
    Asteroid* asTest = dynamic_cast<Asteroid*>(e);
    if (asTest != nullptr)
    {
        float randomScale = ((rand() % 9) + 8) / 10.0f;
        e->setScale(randomScale * 1.2f, randomScale * 1.2f);
    }
}

void Game::spawnEnemies()
{
    enemyTimer++;
    if (enemyTimer < enemySpawnInterval) return;

    int enemyType = rand() % 10;
    float spawnX = static_cast<float>(rand() % (WINDOW_WIDTH - 60));

    Enemy* e = createEnemyForLevel(enemyType, spawnX);
    if (e != nullptr)
    {
        applyAsteroidScaling(e);
        e->setPosition(spawnX, -60);
        enemies.add(e);
    }
    enemyTimer = 0;
}

void Game::spawnPowerups()
{
    powerupTimer++;
    if (powerupTimer < 600) return;

    PowerUp* p = new PowerUp();
    p->type = rand() % 3;
    if (p->type == 0) p->init(texPowerupMulti, 25, 15);
    else if (p->type == 1) p->init(texPowerupShield, 25, 15);
    else p->init(texPowerupRepair, 20, 20);
    p->setPosition(static_cast<float>(rand() % (WINDOW_WIDTH - 30)), -30);
    powerups.add(p);
    powerupTimer = 0;
}

void Game::spawnResources()
{
    resourceTimer++;
    if (resourceTimer < 900) return;

    Resource* r = new Resource();
    r->init(texResource, 25, 25);
    r->setPosition(static_cast<float>(rand() % (WINDOW_WIDTH - 30)), -30);
    resources.add(r);
    resourceTimer = 0;
}

void Game::saveGame()
{
    if (savedPlayerState != nullptr)
    {
        delete savedPlayerState;
    }
    savedPlayerState = new Player(*player);
    hasSavedGame = true;
    savedLevel = currentLevel;
    savedEnemyTimer = enemyTimer;
    savedPowerupTimer = powerupTimer;
    savedResourceTimer = resourceTimer;
    cout << "Game saved! Score: " << player->getScore() << " HP: " << player->getHP() << endl;
}

void Game::loadGame()
{
    if (!hasSavedGame)
    {
        cout << "No saved game found!" << endl;
        return;
    }
    delete player;
    player = new Player(*savedPlayerState);
    player->init(texPlayer, 40, 40);
    player->setPosition((WINDOW_WIDTH / 2) - 20, WINDOW_HEIGHT - 100);
    currentLevel = savedLevel;
    enemyTimer = savedEnemyTimer;
    powerupTimer = savedPowerupTimer;
    resourceTimer = savedResourceTimer;
    enemies = GameObjectList();
    bullets = GameObjectList();
    enemyBullets = GameObjectList();
    powerups = GameObjectList();
    resources = GameObjectList();
    gameOver = false;
    cout << "Game loaded! Score: " << player->getScore() << " HP: " << player->getHP() << endl;
}

void Game::spawnBullet(float x, float y)
{
    Bullet* b = new Bullet();
    b->init(texBullet, 10, 20);
    b->setPosition(x, y);
    bullets.add(b);
}

void Game::spawnEnemyBullet(float x, float y, float vx, float vy)
{
    EnemyBullet* eb = new EnemyBullet();
    eb->init(texEnemyBullet, 10, 20);
    eb->setPosition(x, y);
    eb->setVelocity(vx, vy);
    enemyBullets.add(eb);
}

void Game::run()
{
    while (window.isOpen())
    {
        handleInput();
        if (gameState == 1 && !gameOver)
        {
            update();
        }
        render();
    }
}

void Game::handleInput()
{
    sf::Event e;
    while (window.pollEvent(e))
    {
        if (e.type == sf::Event::Closed) window.close();
        if (gameState == 0) handleMenuInput(e);
        else if (gameState == 1)
        {
            if (gameOver) handleGameOverInput(e);
            else handleGameplayInput(e);
        }
        else if (gameState == 2) handlePauseInput(e);
    }
    handleGameplayKeys();
}

void Game::updateLevel()
{
    int score = player->getScore();
    if (currentLevel == 1 && score >= level2Score)
    {
        currentLevel = 2;
        enemySpawnInterval = 45;
        levelText.setString("LEVEL 2");
        levelTransitionTimer = 180;
        levelText.setPosition(WINDOW_WIDTH / 2 - levelText.getLocalBounds().width / 2, WINDOW_HEIGHT / 2);
    }
    else if (currentLevel == 2 && score >= level3Score)
    {
        currentLevel = 3;
        enemySpawnInterval = 30;
        levelText.setString("LEVEL 3");
        levelTransitionTimer = 180;
        levelText.setPosition(WINDOW_WIDTH / 2 - levelText.getLocalBounds().width / 2, WINDOW_HEIGHT / 2);
    }
    else if (currentLevel == 3 && score >= levelBossScore)
    {
        currentLevel = 4;
        levelText.setString("BOSS LEVEL");
        levelText.setFillColor(sf::Color::Red);
        levelTransitionTimer = 180;
        levelText.setPosition(WINDOW_WIDTH / 2 - levelText.getLocalBounds().width / 2, WINDOW_HEIGHT / 2);
    }
}

void Game::update()
{
    if (gameStartTime > 0) gameTimeSeconds = static_cast<int>(difftime(time(0), gameStartTime));
    if (flashTimer > 0) flashTimer--;
    player->update();
    if (fireCooldown < fireIntervalFrames) fireCooldown++;
    if (doubleFireTimer > 0)
    {
        doubleFireTimer--;
        if (doubleFireTimer == 0) fireIntervalFrames = 20;
    }
    if (levelTransitionTimer > 0) levelTransitionTimer--;
    enemies.updateAll();
    bullets.updateAll();
    enemyBullets.updateAll();
    powerups.updateAll();
    resources.updateAll();
    checkCollisions();
    spawnManager();
    updateLevel();
}

void Game::returnToMainMenu()
{
    bgMusic.stop();
    bgMusic.play();
    enemies = GameObjectList();
    bullets = GameObjectList();
    enemyBullets = GameObjectList();
    powerups = GameObjectList();
    resources = GameObjectList();
    gameOver = false;
    currentLevel = 1;
    enemySpawnInterval = 60;
    fireCooldown = 0;
    fireIntervalFrames = 20;
    doubleFireTimer = 0;
    levelTransitionTimer = 0;
    resourceTimer = 0;
    gameOverSelection = 0;
    showNameInput = false;
    scoreSaved = false;
    gameState = 0;
    mainMenu->reset();
}

void Game::startNewGame()
{
    bgMusic.stop();
    bgMusic.play();
    if (savedPlayerState != nullptr)
    {
        delete savedPlayerState;
        savedPlayerState = nullptr;
    }
    hasSavedGame = false;
    delete player;
    player = new Player();
    player->init(texPlayer, 40, 40);
    player->setPosition((WINDOW_WIDTH / 2) - 20, WINDOW_HEIGHT - 100);
    enemies = GameObjectList();
    bullets = GameObjectList();
    enemyBullets = GameObjectList();
    powerups = GameObjectList();
    resources = GameObjectList();
    enemyTimer = 0;
    powerupTimer = 0;
    resourceTimer = 0;
    gameOver = false;
    currentLevel = 1;
    enemySpawnInterval = 60;
    fireCooldown = 0;
    fireIntervalFrames = 20;
    doubleFireTimer = 0;
    levelTransitionTimer = 0;
    gameState = 1;
    gameStartTime = time(0);
    gameTimeSeconds = 0;
    scoreSaved = false;
    nameInput->clear();
    gameOverSelection = 0;
    showNameInput = false;
}

void Game::renderScoreboard()
{
    sf::Text title;
    title.setFont(font);
    title.setString("HIGH SCORES");
    title.setCharacterSize(50);
    title.setFillColor(sf::Color::White);
    title.setPosition(WINDOW_WIDTH / 2 - 150, 50);
    window.draw(title);

    int displayCount = scoreManager->getScoreCount();
    if (displayCount > 10) displayCount = 10;

    for (int i = 0; i < displayCount; i++)
    {
        ScoreEntry entry = scoreManager->getScore(i + scoreboardScroll);
        int mins = entry.timeSeconds / 60;
        int secs = entry.timeSeconds % 60;

        string line = to_string(i + 1 + scoreboardScroll) + ". " +
            string(entry.playerName) + " - " +
            to_string(entry.score) + " pts - " +
            to_string(mins) + "m " + to_string(secs) + "s";

        sf::Text scoreText;
        scoreText.setFont(font);
        scoreText.setString(line);
        scoreText.setCharacterSize(24);
        scoreText.setFillColor(sf::Color::White);
        scoreText.setPosition(100, 150 + i * 40);
        window.draw(scoreText);
    }

    sf::Text backText;
    backText.setFont(font);
    backText.setString("Press ESC to go back | UP/DOWN to scroll");
    backText.setCharacterSize(20);
    backText.setFillColor(sf::Color(200, 200, 200));
    backText.setPosition(WINDOW_WIDTH / 2 - 220, WINDOW_HEIGHT - 50);
    window.draw(backText);
}

void Game::renderMainMenu()
{
    mainMenu->draw(window);

    if (mainMenu->getPressedItem() == 1 && !hasSavedGame)
    {
        sf::Text noSaveText;
        noSaveText.setFont(font);
        noSaveText.setString("No saved game found!");
        noSaveText.setCharacterSize(24);
        noSaveText.setFillColor(sf::Color::Red);
        noSaveText.setPosition(WINDOW_WIDTH / 2 - 120, WINDOW_HEIGHT - 80);
        window.draw(noSaveText);
    }
}

void Game::renderGameOverTitle()
{
    sf::RectangleShape dimOverlay(sf::Vector2f(WINDOW_WIDTH, WINDOW_HEIGHT));
    dimOverlay.setFillColor(sf::Color(0, 0, 0, 180));
    window.draw(dimOverlay);

    sf::Text t;
    t.setFont(font);
    t.setString("GAME OVER");
    t.setCharacterSize(60);
    sf::FloatRect bounds = t.getLocalBounds();
    t.setPosition(WINDOW_WIDTH / 2 - bounds.width / 2, WINDOW_HEIGHT / 2 - 180);
    t.setFillColor(sf::Color::Red);
    window.draw(t);

    sf::Text scoreText;
    scoreText.setFont(font);
    scoreText.setString("Final Score: " + to_string(player->getScore()));
    scoreText.setCharacterSize(35);
    scoreText.setFillColor(sf::Color::White);
    bounds = scoreText.getLocalBounds();
    scoreText.setPosition(WINDOW_WIDTH / 2 - bounds.width / 2, WINDOW_HEIGHT / 2 - 100);
    window.draw(scoreText);

    int mins = gameTimeSeconds / 60;
    int secs = gameTimeSeconds % 60;
    sf::Text timeText;
    timeText.setFont(font);
    timeText.setString("Time: " + to_string(mins) + "m " + to_string(secs) + "s");
    timeText.setCharacterSize(30);
    timeText.setFillColor(sf::Color::White);
    bounds = timeText.getLocalBounds();
    timeText.setPosition(WINDOW_WIDTH / 2 - bounds.width / 2, WINDOW_HEIGHT / 2 - 50);
    window.draw(timeText);
}

void Game::renderNameInputScreen()
{
    namePromptText.setPosition(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2 + 30);
    window.draw(namePromptText);

    sf::RectangleShape inputBox(sf::Vector2f(300, 50));
    inputBox.setPosition(WINDOW_WIDTH / 2 - 150, WINDOW_HEIGHT / 2 + 80);
    inputBox.setFillColor(sf::Color(50, 50, 50));
    inputBox.setOutlineThickness(3);
    inputBox.setOutlineColor(sf::Color::Yellow);
    window.draw(inputBox);

    string displayName = nameInput->getText();
    if (displayName.empty()) displayName = "_";
    nameInputText.setString(displayName);
    nameInputText.setPosition(WINDOW_WIDTH / 2 - 140, WINDOW_HEIGHT / 2 + 90);
    window.draw(nameInputText);

    sf::Text instructions;
    instructions.setFont(font);
    instructions.setString("Press ENTER to save | ESC to cancel");
    instructions.setCharacterSize(22);
    instructions.setFillColor(sf::Color(200, 200, 200));
    instructions.setPosition(WINDOW_WIDTH / 2 - 200, WINDOW_HEIGHT / 2 + 150);
    window.draw(instructions);
}

void Game::renderGameOverButtons()
{
    for (int i = 0; i < 3; i++)
    {
        bool isDisabled = (i == 0 && scoreSaved);

        if (isDisabled)
        {
            gameOverButtonText[i].setString("Score Saved!");
            gameOverButtonText[i].setFillColor(sf::Color(100, 100, 100));
        }
        else
        {
            if (i == 0) gameOverButtonText[i].setString("Save Score");

            if (i == gameOverSelection)
            {
                gameOverButtonText[i].setFillColor(sf::Color(239, 84, 13, 255));
            }
            else
            {
                gameOverButtonText[i].setFillColor(sf::Color(255, 255, 255, 150));
            }
        }

        sf::FloatRect bounds = gameOverButtonText[i].getLocalBounds();
        gameOverButtonText[i].setPosition(WINDOW_WIDTH / 2 - bounds.width / 2, WINDOW_HEIGHT / 2 + 20 + i * 55);
        window.draw(gameOverButtonText[i]);
    }

    sf::Text instructions;
    instructions.setFont(font);
    instructions.setString("UP/DOWN | ENTER to select");
    instructions.setCharacterSize(20);
    instructions.setFillColor(sf::Color(150, 150, 150));
    instructions.setPosition(WINDOW_WIDTH / 2 - 140, WINDOW_HEIGHT / 2 + 200);
    window.draw(instructions);
}

void Game::renderGameplay()
{
    player->draw(window);
    enemies.drawAll(window);
    bullets.drawAll(window);
    powerups.drawAll(window);
    resources.drawAll(window);
    enemyBullets.drawAll(window); // Render enemy bullets

    string info = "Score: " + to_string(player->getScore()) + " | HP: " + to_string(player->getHP());
    if (!player->hasPermanentMulti())
    {
        info += " | Res: " + to_string(player->getResourceCount()) + "/8";
    }
    else if (player->getMaxHP() == 100)
    {
        info += " | Res: " + to_string(player->getResourceCount()) + "/10";
    }
    else
    {
        info += " | Res: " + to_string(player->getResourceCount());
    }
    if (player->hasShield()) info += " [SHIELD]";
    if (player->hasMulti()) info += " [MULTI]";

    uiText.setString(info);
    uiText.setPosition(10, 10);
    window.draw(uiText);

    if (player->isMultishotReady() || player->isHPUpgradeReady())
    {
        sf::Text upgradeNotif;
        upgradeNotif.setFont(font);
        if (player->isMultishotReady())
        {
            upgradeNotif.setString("UPGRADE READY! Press 'U' for MULTISHOT");
        }
        else
        {
            upgradeNotif.setString("UPGRADE READY! Press 'U' for MAX HP");
        }
        upgradeNotif.setCharacterSize(28);

        static int pulseTimer = 0;
        pulseTimer++;
        if ((pulseTimer / 30) % 2 == 0)
        {
            upgradeNotif.setFillColor(sf::Color(255, 215, 0));
        }
        else
        {
            upgradeNotif.setFillColor(sf::Color(255, 255, 255));
        }

        sf::FloatRect bounds = upgradeNotif.getLocalBounds();
        upgradeNotif.setPosition(WINDOW_WIDTH / 2 - bounds.width / 2, 50);
        window.draw(upgradeNotif);
    }

    // Flash effect
    if (flashTimer > 0)
    {
        sf::Color c = flashRect.getFillColor();
        c.a = (sf::Uint8)((flashTimer / 15.0f) * 150);
        flashRect.setFillColor(c);
        window.draw(flashRect);
    }

    if (showDebugInfo)
    {
        displayPlayerDebugInfo(*player, window, font);
    }

    levelInfoText.setString("Level " + to_string(currentLevel));
    sf::FloatRect lvlBounds = levelInfoText.getLocalBounds();
    levelInfoText.setPosition(WINDOW_WIDTH / 2.0f - lvlBounds.width / 2.0f, 10.0f);
    window.draw(levelInfoText);

    if (levelTransitionTimer > 0)
    {
        window.draw(levelText);
    }
}

void Game::render()
{
    window.clear();
    window.draw(sprBackground);
    if (gameState == 0)
    {
        if (showScoreboard)
        {
            renderScoreboard();
        }
        else
        {
            renderMainMenu();
        }
    }
    else
    {
        if (gameOver)
        {
            renderGameOverTitle();

            if (showNameInput)
            {
                renderNameInputScreen();
            }
            else
            {
                renderGameOverButtons();
            }
        }
        else
        {
            renderGameplay();
        }
        if (gameState == 2)
        {
            pauseMenu->draw(window);
        }
    }
    window.display();
}