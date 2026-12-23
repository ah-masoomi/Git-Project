#pragma once
#include <string>
#include <iostream>
#include "datastructures/MyHashMap.hpp"
#include "core/VcsException.hpp"

using namespace std;

class RefTable {
private:
    MyHashMap<string, string> refs;

public:
    RefTable();
    void setRef(const string& branchName, const string& commitId);
    string getRef(const string& branchName) const;
    bool hasRef(const string& branchName) const;
    void removeRef(const string& branchName);
    MyArrayList<string> getBranchNames() const;
};