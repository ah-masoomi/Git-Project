#pragma once
#include <string>
#include "core/Repository.hpp"

class LcaFinder {
public:
    static std::string findLca(const Repository& repo, const std::string& headA, const std::string& headB);
};