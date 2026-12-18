#include "core/TrackedFile.hpp"

TrackedFile::TrackedFile() : path(""), hash(""), sourceCommitId("") {}

TrackedFile::TrackedFile(const std::string& p, const std::string& h, const std::string& src)
    : path(p), hash(h), sourceCommitId(src) {}

bool TrackedFile::isPointer() const {
    return !sourceCommitId.empty();
}

bool TrackedFile::operator<(const TrackedFile& other) const {
    return path < other.path;
}

bool TrackedFile::operator==(const TrackedFile& other) const {
    return path == other.path;
}