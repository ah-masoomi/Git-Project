#pragma once
#include <string>
#include <iostream>
#include "datastructures/MyArrayList.hpp"

using namespace std;

class MergeState {
public:
    string sourceBranch;
    string targetBranch;
    string baseCommitId;
    string sourceHeadId;
    string targetHeadId;
    MyArrayList<string> conflictFiles;

    MergeState();
};