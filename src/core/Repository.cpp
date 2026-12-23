#include "core/Repository.hpp"

using namespace std;

Repository::Repository()
    : workingDir(""), headRef("main"), headCommit(""), detached(false), mergeInProgress(false) {}

Repository::Repository(const string& dir)
    : workingDir(dir), headRef("main"), headCommit(""), detached(false), mergeInProgress(false) {}