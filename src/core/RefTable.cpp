#include "core/RefTable.hpp"

RefTable::RefTable() {}

void RefTable::setRef(const std::string& branchName, const std::string& commitId) {
    refs.put(branchName, commitId);
}

std::string RefTable::getRef(const std::string& branchName) const {
    return refs.get(branchName);
}

bool RefTable::hasRef(const std::string& branchName) const {
    return refs.containsKey(branchName);
}

void RefTable::removeRef(const std::string& branchName) {
    refs.remove(branchName);
}

MyArrayList<std::string> RefTable::getBranchNames() const {
    return refs.keys();
}