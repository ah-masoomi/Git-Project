#include "core/TrackedFile.hpp"

using namespace std;

TrackedFile::TrackedFile() : path(""), hash(""), sourceCommitId("") {}

TrackedFile::TrackedFile(const string& p, const string& h, const string& src)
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