#pragma once
#include <string>
#include <cstddef>
#include "datastructures/MyLinkedList.hpp"

class Branch {
public:
    std::string name;
    std::string parentBranch;
    std::string forkCommitId;
    MyLinkedList<std::string> commitIds;

    Branch();
    Branch(const std::string& n, const std::string& parent, const std::string& forkId);
};