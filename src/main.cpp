#include <iostream>
#include <string>
#include "view/ConsoleView.hpp"

int main(int argc, char** argv) {
    std::string workingDir = ".";
    if (argc > 1) workingDir = argv[1];
    ConsoleView::run(workingDir);
    return 0;
}