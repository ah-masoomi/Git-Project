#include <iostream>
#include <string>
#include "view/ConsoleView.hpp"

using namespace std;

int main(int argc, char** argv) {
    string workingDir = ".";
    if (argc > 1) workingDir = argv[1];
    ConsoleView::run(workingDir);
    return 0;
}