//
// Created by jan-havlis on 11/16/25.
//

#include "TerminalManager.h"
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <chrono>
#include <thread>
#include <regex>

TerminalManager* TerminalManager::s_instance = nullptr;

TerminalManager::TerminalManager() : ansiSupported(false) {
#ifdef _WIN32
    hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    enableVirtualTerminal();
#else
    ansiSupported = true; // Unix suports ANSI almost whole their existance.
#endif
}

#ifdef _WIN32
void TerminalManager::enableVirtualTerminal() {
    DWORD mode = 0;
    if (GetConsoleMode(hConsole, &mode)) {
        mode |= ENABLE_VIRTUAL_TERMINAL_PROCESSING;
        if (SetConsoleMode(hConsole, mode)) {
            ansiSupported = true;
        }
    }
}
#endif

std::string TerminalManager::stripAnsi(const std::string& text) {
    // Regex to remove ANSI escapes
    static std::regex ansiRegex("\x1B\\[[0-9;]*[a-zA-Z]");
    return std::regex_replace(text, ansiRegex, "");
}

TerminalManager *TerminalManager::getInstance() {
    if (!s_instance) {
        s_instance = new TerminalManager();
    }
    return s_instance;
}

std::string TerminalManager::readImmediateInput() {
    std::string userInput = "";
    std::cin >> userInput;
    return userInput;
}

std::string TerminalManager::formatText(std::string inText) {
    size_t pos = 0;
    std::string spaces = "\t";
    // like top padding
    inText.insert(0, "\n");

    // like left padding
    while ((pos = inText.find('\n', pos)) != std::string::npos) {
        pos++;
        if (pos < inText.length()) {
            inText.insert(pos, spaces);
            pos++;
        }
    }
    return inText;
}

void TerminalManager::writeImmediateOutput(std::string output) {
    output = formatText(output);
#ifdef _WIN32
    if (ansiSupported) {
        std::cout << output << std::endl;
    } else {
        // EOL Windows strip ANSI
        std::cout << stripAnsi(output) << std::endl;
    }
#else
    // Unix, standart output
    std::cout << output << std::endl;
#endif
}

void TerminalManager::sleepFor(int miliseconds) {
    auto target = std::chrono::steady_clock::now() + std::chrono::milliseconds(miliseconds);
    std::this_thread::sleep_until(target);
}

void TerminalManager::waitForEnter() {
    writeImmediateOutput("\tPress Enter to continue.");
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // ignores everything untill it gets \n
}

void TerminalManager::clearTty() {
#ifdef _WIN32
    if (ansiSupported) {
        // In suported modern versions of Windows
        std::cout << "\x1B[2J\x1B[H";
    } else {
        // Fallback - system("cls") for EOL Windows
        system("cls");
    }
#else
    // Unix
    std::cout << "\x1B[2J\x1B[H";
#endif
    std::cout.flush();
}

void TerminalManager::waitAndClear() {
    this->waitForEnter();
    this->clearTty();
}

bool TerminalManager::matchIO(const std::vector<std::pair<char, std::string>>& actionMap, char input) {
    for (const auto& action : actionMap) {
        if (action.first == input) return true;
    }
    return false;
}

char TerminalManager::actionMenu(const std::vector<std::pair<char, std::string>>& actionMap) {
    // Display available actions
    for (const auto& pair : actionMap) {
        std::string message = "\tPress \x1B[1m" + std::string(1, pair.first) + "\x1B[0m to " + pair.second + ".";
        writeImmediateOutput(message);
    }

    char input;
    std::string helper;
    bool isValid;

    do {
        std::getline(std::cin, helper);
        input = helper.empty() ? '\0' : helper.at(0); // handle empty input
        isValid = matchIO(actionMap, input);

        if (!isValid) {
            writeImmediateOutput("No character match, try again...");
        }
    } while (!isValid);
    return input;
}
