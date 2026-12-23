#include "service/HistoryService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include "datastructures/MyPriorityQueue.hpp"
#include <iostream>
#include <iomanip>
#include <ctime>
#include <sstream>

using namespace std;

namespace {

string formatTimestamp(int64_t ts) {
    time_t t = static_cast<time_t>(ts);
    tm* tmInfo = localtime(&t);
    ostringstream oss;
    oss << put_time(tmInfo, "%Y-%m-%d %H:%M");
    return oss.str();
}

struct SearchResult {
    int score;
    int64_t timestamp;
    string hash;
    string message;

    bool operator<(const SearchResult& other) const {
        if (score != other.score) return score < other.score;
        return timestamp < other.timestamp;
    }
};

string toLower(const string& s) {
    string out = s;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'A' && out[i] <= 'Z') out[i] = out[i] + ('a' - 'A');
    }
    return out;
}

}

void HistoryService::log(const Repository& repo) {
    if (repo.commitIndex.isEmpty()) {
        cout << "No commits yet\n";
        return;
    }

    if (repo.detached) {
        string cur = repo.headCommit;
        while (!cur.empty()) {
            const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
            if (!c) break;
            cout << "commit " << c->hash << "\n";
            cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
            cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
            cout << "    " << c->message << "\n\n";
            cur = c->parentHash;
        }
        return;
    }

    string curBranch = repo.headRef;
    while (true) {
        MyArrayList<string> commits = repo.branches.getBranchCommits(curBranch);
        for (int i = static_cast<int>(commits.size()) - 1; i >= 0; --i) {
            const Commit* c = repo.commitIndex.find(Commit(commits.get(static_cast<size_t>(i)), "", "", "", 0, ""));
            if (!c) continue;
            cout << "commit " << c->hash << "\n";
            cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
            cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
            cout << "    " << c->message << "\n\n";
        }

        string forkId = repo.branches.getForkCommitId(curBranch);
        string parentName = repo.branches.getParentName(curBranch);
        if (forkId.empty() || parentName.empty()) break;

        string next = parentName;
        while (!next.empty()) {
            bool foundInThisBranch = false;
            MyArrayList<string> parentCommits = repo.branches.getBranchCommits(next);
            for (size_t i = 0; i < parentCommits.size(); ++i) {
                if (parentCommits.get(i) == forkId) { foundInThisBranch = true; break; }
            }
            if (foundInThisBranch) break;
            string p = repo.branches.getParentName(next);
            if (p.empty()) break;
            next = p;
        }
        if (next.empty()) break;
        curBranch = next;
    }
}

void HistoryService::show(const Repository& repo, const string& commitId) {
    const Commit* c = repo.commitIndex.find(Commit(commitId, "", "", "", 0, ""));
    if (!c) throw CommitNotFoundException("Commit not found: " + commitId);

    cout << "commit " << c->hash << "\n";
    cout << "Author: " << c->authorName << " <" << c->authorEmail << ">\n";
    cout << "Date: " << formatTimestamp(c->timestamp) << "\n";
    cout << "Message: " << c->message << "\n\n";

    const Commit* parent = c->parentHash.empty() ? nullptr : repo.commitIndex.find(Commit(c->parentHash, "", "", "", 0, ""));

    MyArrayList<string> changed;
    for (size_t i = 0; i < c->files.size(); ++i) {
        const TrackedFile& tf = c->files.get(i);
        if (tf.sourceCommitId.empty()) changed.add(tf.path);
    }

    if (parent) {
        for (size_t i = 0; i < parent->files.size(); ++i) {
            const TrackedFile& pf = parent->files.get(i);
            bool stillThere = false;
            for (size_t j = 0; j < c->files.size(); ++j) {
                if (c->files.get(j).path == pf.path) { stillThere = true; break; }
            }
            if (!stillThere) changed.add(pf.path);
        }
    }

    if (!changed.isEmpty()) {
        cout << "Changed files:\n";
        for (size_t i = 0; i < changed.size(); ++i) {
            cout << "  " << changed.get(i) << "\n";
        }
    }
}

void HistoryService::search(const Repository& repo, const string& keyword) {
    MyArrayList<Commit> all = repo.commitIndex.inorder();
    string kw = toLower(keyword);
    MyPriorityQueue<SearchResult> pq;

    for (size_t i = 0; i < all.size(); ++i) {
        const Commit& c = all.get(i);
        string msg = toLower(c.message);
        int count = 0;
        size_t pos = 0;
        while ((pos = msg.find(kw, pos)) != string::npos) {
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
        cout << "No matches found\n";
        return;
    }

    while (!pq.isEmpty()) {
        SearchResult r = pq.pop();
        cout << r.hash << " (" << r.score << " matches): " << r.message << "\n";
    }
}