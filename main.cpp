#include "GameController.h"

int main() {
    GameController* gameController = GameController::getInstance();
    gameController->start();
    delete gameController;

    return 0;
}
