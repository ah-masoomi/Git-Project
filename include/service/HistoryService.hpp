#pragma once
#include <string>
#include "core/Repository.hpp"

class HistoryService {
public:
    static void log(const Repository& repo);
    static void show(const Repository& repo, const std::string& commitId);
    static void search(const Repository& repo, const std::string& keyword);
};