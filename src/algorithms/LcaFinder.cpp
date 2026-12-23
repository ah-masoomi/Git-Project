#include "algorithms/LcaFinder.hpp"
#include "core/VcsExceptions.hpp"
#include "datastructures/MyHashMap.hpp"
#include <iostream>

using namespace std;

string LcaFinder::findLca(const Repository& repo, const string& headA, const string& headB) {
    MyHashMap<string, bool> visited;

    string cur = headA;
    while (!cur.empty()) {
        visited.put(cur, true);
        const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
        if (!c) break;
        cur = c->parentHash;
    }

    cur = headB;
    while (!cur.empty()) {
        if (visited.containsKey(cur)) return cur;
        const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
        if (!c) break;
        cur = c->parentHash;
    }

    return "";
}