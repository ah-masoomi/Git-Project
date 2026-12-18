#include "core/Branch.hpp"

Branch::Branch() : name(""), parentBranch(""), forkCommitId("") {}

Branch::Branch(const std::string& n, const std::string& parent, const std::string& forkId)
    : name(n), parentBranch(parent), forkCommitId(forkId) {}