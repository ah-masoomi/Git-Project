#pragma once
#include <string>
#include "core/Commit.hpp"
#include "core/Config.hpp"
#include "core/RefTable.hpp"
#include "core/Conflict.hpp"
#include "core/Branch.hpp"
#include "core/StagingEntry.hpp"
#include "datastructures/BST.hpp"
#include "datastructures/AVLTree.hpp"
#include "datastructures/MyHashMap.hpp"

class Repository {
public:
    std::string workingDir;
    std::string headRef;
    std::string headCommit;
    bool detached;
    Config config;
    RefTable refTable;
    BST<Commit> commitIndex;
    AVLTree<StagingEntry> stagingArea;
    MyHashMap<std::string, Branch> branches;
    MergeState mergeState;
    bool mergeInProgress;

    Repository();
    Repository(const std::string& dir);
};