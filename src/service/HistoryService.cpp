#include "service/HistoryService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include "datastructures/MyPriorityQueue.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

namespace {

std::string formatTimestamp(std::int64_t ts) {
    std::time_t t = static_cast<std::time_t>(ts);
    std::tm* tmInfo = std::localtime(&t);
    std::ostringstream oss;
    oss << std::put_time(tmInfo, "%Y-%m-%d %H:%M");
    return oss.str();
}

struct SearchResult {
    int score;
    std::int64_t timestamp;
    std::string hash;
    std::string message;

    bool operator<(const SearchResult& other) const {
        if (score != other.score) return score < other.score;
        return timestamp < other.timestamp;
    }
};

std::string toLower(const std::string& s) {
    std::string out = s;
    for (std::size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'A' && out[i] <= 'Z') out[i] = out[i] + ('a' - 'A');
    }
    return out;
}

}

void HistoryService::log(const Repository& repo) {
    if (repo.commitIndex.isEmpty()) {
        std::cout << "No commits yet\n";
        return;
    }

    if (repo.detached) {
        std::string cur = repo.headCommit;
        while (!cur.empty()) {
            const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
            if (!c) break;
            std::cout << "commit " << c->hash << "\n";
            std::cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
            std::cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
            std::cout << "    " << c->message << "\n\n";
            cur = c->parentHash;
        }
        return;
    }

    std::string branchName = repo.headRef;
    std::string curBranch = branchName;

    while (true) {
        MyArrayList<std::string> commits = repo.branches.getBranchCommits(curBranch);
        for (int i = static_cast<int>(commits.size()) - 1; i >= 0; --i) {
            const Commit* c = repo.commitIndex.find(Commit(commits.get(static_cast<std::size_t>(i)), "", "", "", 0, ""));
            if (!c) continue;
            std::cout << "commit " << c->hash << "\n";
            std::cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
            std::cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
            std::cout << "    " << c->message << "\n\n";
        }

        std::string forkId = repo.branches.getForkCommitId(curBranch);
        std::string parentName = repo.branches.getParentName(curBranch);
        if (forkId.empty() || parentName.empty()) break;

        const Commit* forkCommit = repo.commitIndex.find(Commit(forkId, "", "", "", 0, ""));
        if (!forkCommit) break;

        std::string next = parentName;
        while (!next.empty()) {
            bool foundInThisBranch = false;
            MyArrayList<std::string> parentCommits = repo.branches.getBranchCommits(next);
            for (std::size_t i = 0; i < parentCommits.size(); ++i) {
                if (parentCommits.get(i) == forkId) { foundInThisBranch = true; break; }
            }
            if (foundInThisBranch) break;
            std::string p = repo.branches.getParentName(next);
            if (p.empty()) break;
            next = p;
        }
        if (next.empty()) break;
        curBranch = next;
    }
}

void HistoryService::show(const Repository& repo, const std::string& commitId) {
    const Commit* c = repo.commitIndex.find(Commit(commitId, "", "", "", 0, ""));
    if (!c) throw CommitNotFoundException("Commit not found: " + commitId);

    std::cout << "commit " << c->hash << "\n";
    std::cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
    std::cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
    std::cout << "Message: " << c->message << "\n\n";

    const Commit* parent = c->parentHash.empty() ? nullptr : repo.commitIndex.find(Commit(c->parentHash, "", "", "", 0, ""));

    MyArrayList<std::string> changed;
    for (std::size_t i = 0; i < c->files.size(); ++i) {
        const TrackedFile& tf = c->files.get(i);
        if (tf.sourceCommitId.empty()) {
            changed.add(tf.path);
        }
    }

    if (parent) {
        for (std::size_t i = 0; i < parent->files.size(); ++i) {
            const TrackedFile& pf = parent->files.get(i);
            bool stillThere = false;
            for (std::size_t j = 0; j < c->files.size(); ++j) {
                if (c->files.get(j).path == pf.path) { stillThere = true; break; }
            }
            if (!stillThere) changed.add(pf.path);
        }
    }

    if (!changed.isEmpty()) {
        std::cout << "Changed files:\n";
        for (std::size_t i = 0; i < changed.size(); ++i) {
            std::cout << "  " << changed.get(i) << "\n";
        }
    }
}

void HistoryService::search(const Repository& repo, const std::string& keyword) {
    MyArrayList<Commit> all = repo.commitIndex.inorder();
    std::string kw = toLower(keyword);
    MyPriorityQueue<SearchResult> pq;

    for (std::size_t i = 0; i < all.size(); ++i) {
        const Commit& c = all.get(i);
        std::string msg = toLower(c.message);
        int count = 0;
        std::size_t pos = 0;
        while ((pos = msg.find(kw, pos)) != std::string::npos) {
            ++count;
            pos += kw.size();
        }
        if (count > 0) {
            SearchResult r;
            r.score = count;
            r.timestamp = c.timestamp;
            r.hash = c.hash;
            r.message = c.message;
            pq.push(r);
        }
    }

    if (pq.isEmpty()) {
        std::cout << "No matches found\n";
        return;
    }

    while (!pq.isEmpty()) {
        SearchResult r = pq.pop();
        std::cout << r.hash << " (" << r.score << " matches): " << r.message << "\n";
    }
}