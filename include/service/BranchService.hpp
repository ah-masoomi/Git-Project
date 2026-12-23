#pragma once
#include <string>
#include "core/Repository.hpp"

class BranchService {
public:
    static void createBranch(Repository& repo, const std::string& branchName);
    static void listBranches(const Repository& repo);
    static void checkout(Repository& repo, const std::string& target);
};