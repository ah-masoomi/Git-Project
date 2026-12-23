#pragma once
#include <string>
#include <cstdint>
#include <iostream>
#include "core/TrackedFile.hpp"
#include "datastructures/MyArrayList.hpp"

using namespace std;

class Commit {
public:
    string hash;
    string parentHash;
    string authorName;
    string authorEmail;
    int64_t timestamp;
    string message;
    MyArrayList<TrackedFile> files;

    Commit();
    Commit(const string& h, const string& parent, const string& name,
           const string& email, int64_t ts, const string& msg);
    bool operator<(const Commit& other) const;
    bool operator==(const Commit& other) const;
};