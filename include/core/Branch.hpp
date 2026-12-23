#pragma once
#include <string>
#include <cstddef>
#include <iostream>
#include "datastructures/MyLinkedList.hpp"

using namespace std;

class Branch {
public:
    string name;
    string parentBranch;
    string forkCommitId;
    MyLinkedList<string> commitIds;

    Branch();
    Branch(const string& n, const string& parent, const string& forkId);
};