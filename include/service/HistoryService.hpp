#pragma once
#include <string>
#include <iostream>
#include "core/Repository.hpp"

using namespace std;

class HistoryService {
public:
    static void log(const Repository& repo);
    static void show(const Repository& repo, const string& commitId);
    static void search(const Repository& repo, const string& keyword);
};