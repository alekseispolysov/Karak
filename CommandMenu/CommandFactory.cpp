#include "CommandFactory.h"
#include "MenuCommand.h"
#include "Play.h"
#include "About.h"
#include "Quit.h"
#include "../MainMenu.h"

CommandFactory::CommandFactory() {}

MenuCommand* CommandFactory::createPlayCommand() {
    return new Play();
}

MenuCommand* CommandFactory::createAboutCommand() {
    return new About();
}

MenuCommand* CommandFactory::createQuitCommand() {
    return new Quit();
}
