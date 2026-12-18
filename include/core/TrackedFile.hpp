#pragma once
#include <string>

class TrackedFile {
public:
    std::string path;
    std::string hash;
    std::string sourceCommitId;

    TrackedFile();
    TrackedFile(const std::string& p, const std::string& h, const std::string& src);
    bool isPointer() const;
    bool operator<(const TrackedFile& other) const;
    bool operator==(const TrackedFile& other) const;
};