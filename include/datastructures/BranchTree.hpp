#pragma once
#include <cstddef>
#include <string>
#include "core/VcsException.hpp"
#include "core/Branch.hpp"
#include "datastructures/MyArrayList.hpp"
#include "datastructures/MyHashMap.hpp"

class BranchTree {
private:
    struct TreeNode {
        Branch branch;
        TreeNode* parent;
        MyArrayList<TreeNode*> children;
        TreeNode(const Branch& b, TreeNode* p);
    };

    TreeNode* root;
    MyHashMap<std::string, TreeNode*> nodeMap;

    void destroy(TreeNode* node);
    void collectAll(TreeNode* node, MyArrayList<Branch>& out) const;

public:
    BranchTree();
    ~BranchTree();

    void initialize(const std::string& rootBranchName);
    bool hasBranch(const std::string& name) const;
    TreeNode* getNode(const std::string& name) const;
    Branch* getBranch(const std::string& name);
    const Branch* getBranch(const std::string& name) const;
    void addBranch(const std::string& name, const std::string& parentName, const std::string& forkCommitId);
    void addCommitToBranch(const std::string& branchName, const std::string& commitId);
    void setBranchHead(const std::string& branchName, const std::string& commitId);
    std::string getBranchHead(const std::string& branchName) const;
    MyArrayList<std::string> getAllBranchNames() const;
    MyArrayList<std::string> getChildrenNames(const std::string& branchName) const;
    std::string getParentName(const std::string& branchName) const;
    std::string getForkCommitId(const std::string& branchName) const;
    MyArrayList<std::string> getBranchCommits(const std::string& branchName) const;
    void clear();
};