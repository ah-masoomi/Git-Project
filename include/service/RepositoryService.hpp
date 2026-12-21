#pragma once
#include <string>
#include "core/Repository.hpp"

class RepositoryService {
public:
    static bool isInitialized(const std::string& workingDir);
    static Repository init(const std::string& workingDir);
    static void registerAuthor(Repository& repo, const std::string& name, const std::string& email);
    static Repository loadOrThrow(const std::string& workingDir);
};