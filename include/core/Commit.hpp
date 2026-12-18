#pragma once
#include <string>
#include <cstdint>
#include "core/TrackedFile.hpp"
#include "datastructures/MyArrayList.hpp"

class Commit {
public:
    std::string hash;
    std::string parentHash;
    std::string authorName;
    std::string authorEmail;
    std::int64_t timestamp;
    std::string message;
    MyArrayList<TrackedFile> files;

    Commit();
    Commit(const std::string& h, const std::string& parent, const std::string& name,
           const std::string& email, std::int64_t ts, const std::string& msg);
    bool operator<(const Commit& other) const;
    bool operator==(const Commit& other) const;
};