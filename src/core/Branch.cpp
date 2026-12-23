#include "core/Branch.hpp"

using namespace std;

Branch::Branch() : name(""), parentBranch(""), forkCommitId("") {}

Branch::Branch(const string& n, const string& parent, const string& forkId)
    : name(n), parentBranch(parent), forkCommitId(forkId) {}