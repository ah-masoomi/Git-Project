#pragma once
#include <string>
#include "datastructures/MyArrayList.hpp"

class MergeState {
public:
    std::string sourceBranch;
    std::string targetBranch;
    std::string baseCommitId;
    std::string sourceHeadId;
    std::string targetHeadId;
    MyArrayList<std::string> conflictFiles;

    MergeState();
};