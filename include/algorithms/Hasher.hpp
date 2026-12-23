#pragma once
#include <string>
#include <cstdint>
#include <utility>
#include <iostream>
#include "datastructures/MyArrayList.hpp"

using namespace std;

class Hasher {
public:
    static string sha1(const string& data);
    static string hashBlob(const string& content);
    static string hashCommit(const string& parentHash,
                             const MyArrayList<pair<string, string>>& filePairs,
                             const string& author,
                             int64_t timestamp,
                             const string& message);
};