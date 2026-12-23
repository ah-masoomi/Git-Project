#include "core/RefTable.hpp"

using namespace std;

RefTable::RefTable() {}

void RefTable::setRef(const string& branchName, const string& commitId) {
    refs.put(branchName, commitId);
}

string RefTable::getRef(const string& branchName) const {
    return refs.get(branchName);
}

bool RefTable::hasRef(const string& branchName) const {
    return refs.containsKey(branchName);
}

void RefTable::removeRef(const string& branchName) {
    refs.remove(branchName);
}

MyArrayList<string> RefTable::getBranchNames() const {
    return refs.keys();
}