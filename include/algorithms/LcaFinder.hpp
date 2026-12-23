#pragma once
#include <string>
#include <iostream>
#include "core/Repository.hpp"

using namespace std;

class LcaFinder {
public:
    static string findLca(const Repository& repo, const string& headA, const string& headB);
};