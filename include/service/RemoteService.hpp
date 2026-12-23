#pragma once
#include <string>
#include <iostream>
#include "core/Repository.hpp"
#include "datastructures/MyArrayList.hpp"

using namespace std;

class RemoteService {
public:
    static void setRemote(Repository& repo, const string& remotePath);
    static void push(Repository& repo, const string& branchName);
    static void pull(Repository& repo, const string& branchName);
    static void cloneRepo(const string& remotePath, const string& localPath);
    static void pullRequest(Repository& repo, const MyArrayList<string>& args);
};