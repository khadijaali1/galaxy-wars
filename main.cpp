#include "./headers/Game.h"

int main()
{
    srand(static_cast<unsigned>(time(0)));
    Game* game = Game::getInstance();
    Game* game2 = Game::getInstance();
    cout << "Total Game instances created: " << Game::getInstanceCount() << endl;
    game->run();
    Game::destroyInstance();
    return 0;
}