#include "core/Repository.hpp"

Repository::Repository()
    : workingDir(""), headRef("main"), headCommit(""), detached(false), mergeInProgress(false) {}

Repository::Repository(const std::string& dir)
    : workingDir(dir), headRef("main"), headCommit(""), detached(false), mergeInProgress(false) {}