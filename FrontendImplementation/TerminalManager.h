//
// Created by jan-havlis on 11/16/25.
//

#ifndef TEST_TERMINALMANAGER_H
#define TEST_TERMINALMANAGER_H

#include <array>
#include <iostream>
#include <unordered_map>
#include <vector>

#ifdef _WIN32
    #include <windows.h>
#endif

/**
 * @brief Manages input and output in tty.
 * Manages platform differences.
 * (Stripping ANSI for eol Windows.)
 */
class TerminalManager {
private:
    static TerminalManager* s_instance;

    /**
     * @brief Private constructor (singleton).
     */
    TerminalManager();

    #ifdef _WIN32
        HANDLE hConsole;
        /*
         * @brief Enables ANSI on Windows 10.
         */
        void enableVirtualTerminal();
    #endif

    bool ansiSupported;

    /**
     * @brief Strips ANSI from input text.
     *
     * @param text Input Text (as reference to not copy)
     * @return Text without ANSI formating.
     */
    std::string stripAnsi(const std::string& text);

public:
    /**
    * @brief Returns instance of TerminalManager.
    *
    * When is not existing, then creates it.
    *
    * @return Pointer to TerminalManager instance.
    */
    static TerminalManager* getInstance();

    /**
     * @brief Immediately reads input from tty.
     *
     * @return Input as a string.
     */
    std::string readImmediateInput();

    std::string formatText(std::string inText);

    /**
     * @brief Immediately writes output to tty.
     *
     * @param output Text to output.
     */
    void writeImmediateOutput(std::string output);

    /**
     * @brief Interups execution for specific time.
     *
     * @param miliseconds Sleep time in miliseconds.
     */
    void sleepFor(int miliseconds);

    /**
     * @brief Waits until player preses Enter.
     */
    void waitForEnter();

    /**
     * @brief Clears terminal.
     */
    void clearTty();

    /**
     * @brief Waits until player preses Enter then clears terminal.
     */
    void waitAndClear();

    /**
     * @brief Checks if the input has coresponding action.
     *
     * @param actionMap Map with character and it's description.
     * @param input Inputed character.
     * @return true if character has description.
     */
    bool matchIO(const std::unordered_map<char, std::string>& actionMap, char input);

    bool matchIO(const std::vector<std::pair<char, std::string>>& actionMap, char input);

    /**
     * @brief Shows menu and returns choosen option.
     * Validates input.
     *
     * @param actionMap Map with character and it's description.
     * @return Character coresponding to choosen option.
     */
    char actionMenu(const std::unordered_map<char, std::string>& actionMap);

    char actionMenu(const std::vector<std::pair<char, std::string>>& actionMap);

};

#endif //TEST_TERMINALMANAGER_H
