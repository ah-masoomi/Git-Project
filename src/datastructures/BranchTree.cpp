#include "datastructures/BranchTree.hpp"
#include "core/VcsExceptions.hpp"
#include <iostream>

using namespace std;

BranchTree::TreeNode::TreeNode(const Branch& b, TreeNode* p)
    : branch(b), parent(p) {}

BranchTree::BranchTree() : root(nullptr) {}

BranchTree::~BranchTree() {
    destroy(root);
}

void BranchTree::destroy(TreeNode* node) {
    if (!node) return;
    for (size_t i = 0; i < node->children.size(); ++i) {
        destroy(node->children.get(i));
    }
    delete node;
}

void BranchTree::collectAll(TreeNode* node, MyArrayList<Branch>& out) const {
    if (!node) return;
    out.add(node->branch);
    for (size_t i = 0; i < node->children.size(); ++i) {
        collectAll(node->children.get(i), out);
    }
}

void BranchTree::initialize(const string& rootBranchName) {
    clear();
    Branch b(rootBranchName, "", "");
    root = new TreeNode(b, nullptr);
    nodeMap.put(rootBranchName, root);
}

bool BranchTree::hasBranch(const string& name) const {
    return nodeMap.containsKey(name);
}

BranchTree::TreeNode* BranchTree::getNode(const string& name) const {
    if (!nodeMap.containsKey(name)) return nullptr;
    return nodeMap.get(name);
}

Branch* BranchTree::getBranch(const string& name) {
    TreeNode* node = getNode(name);
    return node ? &node->branch : nullptr;
}

const Branch* BranchTree::getBranch(const string& name) const {
    TreeNode* node = getNode(name);
    return node ? &node->branch : nullptr;
}

void BranchTree::addBranch(const string& name, const string& parentName, const string& forkCommitId) {
    if (hasBranch(name)) throw BranchAlreadyExistsException();
    TreeNode* parentNode = getNode(parentName);
    if (!parentNode) throw BranchNotFoundException("Parent branch not found: " + parentName);
    Branch b(name, parentName, forkCommitId);
    TreeNode* node = new TreeNode(b, parentNode);
    parentNode->children.add(node);
    nodeMap.put(name, node);
}

void BranchTree::addCommitToBranch(const string& branchName, const string& commitId) {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    node->branch.commitIds.addLast(commitId);
}

void BranchTree::setBranchHead(const string& branchName, const string& commitId) {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    if (node->branch.commitIds.isEmpty()) {
        node->branch.commitIds.addLast(commitId);
    } else {
        node->branch.commitIds.getLast() = commitId;
    }
}

string BranchTree::getBranchHead(const string& branchName) const {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    if (node->branch.commitIds.isEmpty()) return "";
    return node->branch.commitIds.getLast();
}

MyArrayList<string> BranchTree::getAllBranchNames() const {
    MyArrayList<string> result;
    MyArrayList<Branch> all;
    collectAll(root, all);
    for (size_t i = 0; i < all.size(); ++i) {
        result.add(all.get(i).name);
    }
    return result;
}

MyArrayList<string> BranchTree::getChildrenNames(const string& branchName) const {
    MyArrayList<string> result;
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    for (size_t i = 0; i < node->children.size(); ++i) {
        result.add(node->children.get(i)->branch.name);
    }
    return result;
}

string BranchTree::getParentName(const string& branchName) const {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    return node->branch.parentBranch;
}

string BranchTree::getForkCommitId(const string& branchName) const {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    return node->branch.forkCommitId;
}

MyArrayList<string> BranchTree::getBranchCommits(const string& branchName) const {
    TreeNode* node = getNode(branchName);
    if (!node) throw BranchNotFoundException();
    return node->branch.commitIds.toArrayList();
}

void BranchTree::clear() {
    destroy(root);
    root = nullptr;
    nodeMap.clear();
}