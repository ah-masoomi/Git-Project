#pragma once
#include <string>
#include <cstdint>
#include <utility>
#include "datastructures/MyArrayList.hpp"

class Hasher {
public:
    static std::string sha1(const std::string& data);
    static std::string hashBlob(const std::string& content);
    static std::string hashCommit(const std::string& parentHash,
                                  const MyArrayList<std::pair<std::string, std::string>>& filePairs,
                                  const std::string& author,
                                  std::int64_t timestamp,
                                  const std::string& message);
};