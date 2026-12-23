#pragma once
#include <string>
#include <iostream>
#include "core/Repository.hpp"

using namespace std;

class MergeService {
public:
    static void merge(Repository& repo, const string& sourceBranch);
    static void mergeAbort(Repository& repo);
    static void conflictResolve(Repository& repo, const string& filePath, const string& choice);
    static void revert(Repository& repo, const string& commitId);
};