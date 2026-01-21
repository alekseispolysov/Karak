#include "Play.h"
#include "../MainMenu.h"
#include "MenuCommand.h"
#include "../MapImplementation/Helper.h"


Play::Play(): MenuCommand('p', "play") {}

bool Play::executeLogic(Game*& game){
    TerminalManager* tty = TerminalManager::getInstance();

    if (game && !MainMenu::continueScreen()) {
        delete game;
        game = nullptr;
        char type = MainMenu::choosePlayerType();
        game = new Game(type);
    }
    if (!game) {
        char type = MainMenu::choosePlayerType();
        game = new Game(type);
    }
    Game::GameResult result = game->loop();

    switch(result) {
        case Game::GameResult::Win:
            MainMenu::winScreen();
            delete game;
            game = nullptr;
            Helper::s_winstate = false;
            break;
        case Game::GameResult::Lose:
            MainMenu::looseScreen();
            delete game;
            game = nullptr;
            Helper::s_looseState = false;
            break;
        default:
            break;
    }

    tty->sleepFor(100);

    return true;
}
