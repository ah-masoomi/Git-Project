#include "core/StagingEntry.hpp"

using namespace std;

StagingEntry::StagingEntry() : path(""), type(ChangeType::ADDED), hash("") {}

StagingEntry::StagingEntry(const string& p, ChangeType t, const string& h)
    : path(p), type(t), hash(h) {}

bool StagingEntry::operator<(const StagingEntry& other) const {
    return path < other.path;
}

bool StagingEntry::operator==(const StagingEntry& other) const {
    return path == other.path;
}