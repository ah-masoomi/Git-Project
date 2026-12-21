#pragma once
#include <string>
#include "core/Repository.hpp"

class CommitService {
public:
    static Commit createCommit(Repository& repo, const std::string& message);
};