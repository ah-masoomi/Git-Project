#pragma once
#include <string>
#include "core/Repository.hpp"
#include "datastructures/MyArrayList.hpp"

class ConsoleView {
public:
    static void run(const std::string& workingDir);
private:
    static MyArrayList<std::string> tokenize(const std::string& line);
    static void printHelp();
    static void handleCommand(const MyArrayList<std::string>& tokens, bool& repoReady, Repository& repo, const std::string& workingDir);
};