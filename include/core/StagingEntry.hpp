#pragma once
#include <string>

enum class ChangeType {
    ADDED,
    MODIFIED,
    DELETED
};

class StagingEntry {
public:
    std::string path;
    ChangeType type;
    std::string hash;

    StagingEntry();
    StagingEntry(const std::string& p, ChangeType t, const std::string& h);
    bool operator<(const StagingEntry& other) const;
    bool operator==(const StagingEntry& other) const;
};