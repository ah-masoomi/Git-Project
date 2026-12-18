#include "core/StagingEntry.hpp"

StagingEntry::StagingEntry() : path(""), type(ChangeType::ADDED), hash("") {}

StagingEntry::StagingEntry(const std::string& p, ChangeType t, const std::string& h)
    : path(p), type(t), hash(h) {}

bool StagingEntry::operator<(const StagingEntry& other) const {
    return path < other.path;
}

bool StagingEntry::operator==(const StagingEntry& other) const {
    return path == other.path;
}