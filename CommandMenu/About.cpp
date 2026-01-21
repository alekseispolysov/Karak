#include "About.h"
#include "MenuCommand.h"
#include <string>

About::About(): MenuCommand('a', "more about game") {}

bool About::executeLogic(Game*& game){
    TerminalManager::getInstance()->writeImmediateOutput(
        "This implementation of the Karak game comes into play as part of a team project for Z00 on Mendelu." +
        std::string("\n\n") +
        "The \x1B[1mgoal\x1B[0m of the game is to explore undergroud and \x1B[1mdefeat the dragon\x1B[0m."
    );
return true;
}
