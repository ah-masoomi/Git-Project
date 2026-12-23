#pragma once
#include <string>
#include <iostream>

using namespace std;

enum class ChangeType {
    ADDED,
    MODIFIED,
    DELETED
};

class StagingEntry {
public:
    string path;
    ChangeType type;
    string hash;

    StagingEntry();
    StagingEntry(const string& p, ChangeType t, const string& h);
    bool operator<(const StagingEntry& other) const;
    bool operator==(const StagingEntry& other) const;
};