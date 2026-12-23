#pragma once
#include <string>
#include <iostream>
#include "core/Commit.hpp"
#include "core/Config.hpp"
#include "core/RefTable.hpp"
#include "core/Conflict.hpp"
#include "core/Branch.hpp"
#include "core/StagingEntry.hpp"
#include "datastructures/BST.hpp"
#include "datastructures/AVLTree.hpp"
#include "datastructures/BranchTree.hpp"

using namespace std;

class Repository {
public:
    string workingDir;
    string headRef;
    string headCommit;
    bool detached;
    Config config;
    RefTable refTable;
    BST<Commit> commitIndex;
    AVLTree<StagingEntry> stagingArea;
    BranchTree branches;
    MergeState mergeState;
    bool mergeInProgress;

    Repository();
    Repository(const string& dir);
};