#pragma once
#include <string>
#include <iostream>

using namespace std;

class TrackedFile {
public:
    string path;
    string hash;
    string sourceCommitId;

    TrackedFile();
    TrackedFile(const string& p, const string& h, const string& src);
    bool isPointer() const;
    bool operator<(const TrackedFile& other) const;
    bool operator==(const TrackedFile& other) const;
};