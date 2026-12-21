#pragma once
#include <string>
#include "core/Repository.hpp"

class WorkspaceService {
public:
    static void addPath(Repository& repo, const std::string& targetPath);
    static void removeFile(Repository& repo, const std::string& filePath);
    static MyArrayList<std::string> lsFiles(const Repository& repo);
    static void printStatus(const Repository& repo);
    static void restore(Repository& repo, const std::string& filePath, bool stagedOnly);
    static void restoreAll(Repository& repo, bool stagedOnly);
};