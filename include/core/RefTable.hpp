#pragma once
#include <string>
#include "datastructures/MyHashMap.hpp"
#include "core/VcsException.hpp"

class RefTable {
private:
    MyHashMap<std::string, std::string> refs;

public:
    RefTable();
    void setRef(const std::string& branchName, const std::string& commitId);
    std::string getRef(const std::string& branchName) const;
    bool hasRef(const std::string& branchName) const;
    void removeRef(const std::string& branchName);
    MyArrayList<std::string> getBranchNames() const;
};