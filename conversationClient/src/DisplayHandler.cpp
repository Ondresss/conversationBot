#include "../headers/DisplayHandler.h"


void DisplayHandler::run() {
    if (displayWorker) {
        displayWorker->start();
    } else {
        throw std::runtime_error("DisplayHandler: displayWorker is null");
    }
}