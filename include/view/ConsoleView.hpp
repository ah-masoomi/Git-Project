#pragma once
#include <string>
#include "core/Repository.hpp"
#include "datastructures/MyArrayList.hpp"

using namespace std;

class ConsoleView {
public:
    static void run(const string& workingDir);
private:
    static MyArrayList<string> tokenize(const string& line);
    static void printHelp();
    static void handleCommand(const MyArrayList<string>& tokens, bool& repoReady, Repository& repo, const string& workingDir);
};