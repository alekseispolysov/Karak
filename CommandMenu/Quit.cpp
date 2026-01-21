#include "Quit.h"
#include "MenuCommand.h"

Quit::Quit(): MenuCommand('q', "quit") {}

bool Quit::executeLogic(Game*& game){
    TerminalManager::getInstance()->writeImmediateOutput(R"delimiter(
        Thanks for playing.
)delimiter");
return false;
}
