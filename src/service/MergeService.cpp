#include "service/MergeService.hpp"
#include "service/CommitService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "algorithms/Hasher.hpp"
#include "algorithms/LcaFinder.hpp"
#include "core/VcsExceptions.hpp"
#include <filesystem>
#include <fstream>
#include <sstream>
#include <ctime>
#include <iostream>

using namespace std;
namespace fs = std::filesystem;

namespace {

const TrackedFile* findFile(const Commit* c, const string& path) {
    if (!c) return nullptr;
    for (size_t i = 0; i < c->files.size(); ++i) {
        if (c->files.get(i).path == path) return &c->files.get(i);
    }
    return nullptr;
}

string readBlob(const Repository& repo, const string& commitId, const TrackedFile& tf) {
    string src = tf.sourceCommitId.empty() ? commitId : tf.sourceCommitId;
    return RepositoryStorage::readFile(repo.workingDir + "/.mygit/commits/" + src + "/files/" + tf.path);
}

}

void MergeService::merge(Repository& repo, const string& sourceBranch) {
    if (repo.mergeInProgress) throw MergeInProgressException();
    if (repo.detached) throw DetachedHeadException();
    if (sourceBranch == repo.headRef) throw InvalidArgumentException("Cannot merge branch into itself");
    if (!repo.branches.hasBranch(sourceBranch)) throw BranchNotFoundException();

    string targetHead = repo.headCommit;
    string sourceHead = repo.branches.getBranchHead(sourceBranch);
    if (sourceHead.empty()) throw NoCommitsException();

    string lca = LcaFinder::findLca(repo, targetHead, sourceHead);
    if (lca == sourceHead) {
        cout << "Already up to date\n";
        return;
    }

    const Commit* base = lca.empty() ? nullptr : repo.commitIndex.find(Commit(lca, "", "", "", 0, ""));
    const Commit* src = repo.commitIndex.find(Commit(sourceHead, "", "", "", 0, ""));
    const Commit* tgt = targetHead.empty() ? nullptr : repo.commitIndex.find(Commit(targetHead, "", "", "", 0, ""));

    MyArrayList<string> touchedPaths;
    for (size_t i = 0; i < src->files.size(); ++i) {
        const TrackedFile& sf = src->files.get(i);
        const TrackedFile* bf = findFile(base, sf.path);
        if (!bf || bf->hash != sf.hash) touchedPaths.add(sf.path);
    }
    if (base) {
        for (size_t i = 0; i < base->files.size(); ++i) {
            const TrackedFile& bf = base->files.get(i);
            if (!findFile(src, bf.path)) touchedPaths.add(bf.path);
        }
    }

    MyArrayList<string> conflicts;

    for (size_t i = 0; i < touchedPaths.size(); ++i) {
        string path = touchedPaths.get(i);
        const TrackedFile* sf = findFile(src, path);
        const TrackedFile* bf = findFile(base, path);
        const TrackedFile* tf = findFile(tgt, path);

        string baseHash = bf ? bf->hash : "";
        string srcHash = sf ? sf->hash : "";
        string tgtHash = tf ? tf->hash : "";

        if (tgtHash == srcHash) continue;
        if (tgtHash == baseHash) {
            string full = repo.workingDir + "/" + path;
            if (sf) {
                string content = readBlob(repo, sourceHead, *sf);
                RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(full));
                RepositoryStorage::writeFile(full, content);
                string stagedFile = repo.workingDir + "/.mygit/staging/" + path;
                RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(stagedFile));
                RepositoryStorage::writeFile(stagedFile, content);
                StagingEntry e(path, ChangeType::ADDED, srcHash);
                if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
                repo.stagingArea.insert(e);
            } else {
                if (fs::exists(full)) fs::remove(full);
                StagingEntry e(path, ChangeType::DELETED, "");
                if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
                repo.stagingArea.insert(e);
            }
            continue;
        }

        conflicts.add(path);

        string ours = tf ? readBlob(repo, targetHead, *tf) : "";
        string theirs = sf ? readBlob(repo, sourceHead, *sf) : "";

        ostringstream merged;
        merged << "<<<<<<< ours\n" << ours;
        if (!ours.empty() && ours.back() != '\n') merged << "\n";
        merged << "=======\n" << theirs;
        if (!theirs.empty() && theirs.back() != '\n') merged << "\n";
        merged << ">>>>>>> theirs\n";

        RepositoryStorage::writeFile(repo.workingDir + "/" + path, merged.str());
    }

    repo.mergeState.sourceBranch = sourceBranch;
    repo.mergeState.targetBranch = repo.headRef;
    repo.mergeState.baseCommitId = lca;
    repo.mergeState.sourceHeadId = sourceHead;
    repo.mergeState.targetHeadId = targetHead;
    repo.mergeState.conflictFiles = conflicts;
    repo.mergeInProgress = true;
    RepositoryStorage::saveMergeState(repo);
    RepositoryStorage::saveStaging(repo);

    if (!conflicts.isEmpty()) {
        cout << "CONFLICT:";
        for (size_t i = 0; i < conflicts.size(); ++i) cout << " " << conflicts.get(i);
        cout << "\n";
        return;
    }

    repo.mergeInProgress = false;
    repo.mergeState = MergeState();
    RepositoryStorage::saveMergeState(repo);
    string msg = "merge branch '" + sourceBranch + "' into '" + repo.headRef + "'";
    repo.stagingArea.clear();
    Commit c = CommitService::createCommit(repo, msg);
    cout << "[" << repo.headRef << " " << c.hash.substr(0, 7) << "] " << msg << "\n";
}

void MergeService::mergeAbort(Repository& repo) {
    if (!repo.mergeInProgress) throw NoMergeInProgressException();

    string targetHead = repo.mergeState.targetHeadId;
    const Commit* tgt = targetHead.empty() ? nullptr : repo.commitIndex.find(Commit(targetHead, "", "", "", 0, ""));
    if (tgt) {
        for (size_t i = 0; i < tgt->files.size(); ++i) {
            const TrackedFile& tf = tgt->files.get(i);
            string src = repo.workingDir + "/.mygit/commits/" +
                         (tf.sourceCommitId.empty() ? targetHead : tf.sourceCommitId) +
                         "/files/" + tf.path;
            string dst = repo.workingDir + "/" + tf.path;
            RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(dst));
            RepositoryStorage::copyFile(src, dst);
        }
    }

    repo.mergeInProgress = false;
    repo.mergeState = MergeState();
    repo.stagingArea.clear();
    RepositoryStorage::saveMergeState(repo);
    RepositoryStorage::saveStaging(repo);
    cout << "Merge aborted\n";
}

void MergeService::conflictResolve(Repository& repo, const string& filePath, const string& choice) {
    if (!repo.mergeInProgress) throw NoMergeInProgressException();
    if (!repo.mergeState.conflictFiles.contains(filePath)) throw ConflictNotResolvableException("Not a conflict file");

    string targetHead = repo.mergeState.targetHeadId;
    string sourceHead = repo.mergeState.sourceHeadId;
    const Commit* tgt = repo.commitIndex.find(Commit(targetHead, "", "", "", 0, ""));
    const Commit* src = repo.commitIndex.find(Commit(sourceHead, "", "", "", 0, ""));
    const TrackedFile* tf = findFile(tgt, filePath);
    const TrackedFile* sf = findFile(src, filePath);

    string full = repo.workingDir + "/" + filePath;

    if (choice == "ours") {
        if (!tf) {
            if (fs::exists(full)) fs::remove(full);
            StagingEntry e(filePath, ChangeType::DELETED, "");
            if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
            repo.stagingArea.insert(e);
        } else {
            string content = readBlob(repo, targetHead, *tf);
            RepositoryStorage::writeFile(full, content);
            RepositoryStorage::writeFile(repo.workingDir + "/.mygit/staging/" + filePath, content);
            StagingEntry e(filePath, ChangeType::MODIFIED, tf->hash);
            if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
            repo.stagingArea.insert(e);
        }
    } else if (choice == "theirs") {
        if (!sf) {
            if (fs::exists(full)) fs::remove(full);
            StagingEntry e(filePath, ChangeType::DELETED, "");
            if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
            repo.stagingArea.insert(e);
        } else {
            string content = readBlob(repo, sourceHead, *sf);
            RepositoryStorage::writeFile(full, content);
            RepositoryStorage::writeFile(repo.workingDir + "/.mygit/staging/" + filePath, content);
            StagingEntry e(filePath, ChangeType::MODIFIED, sf->hash);
            if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
            repo.stagingArea.insert(e);
        }
    } else if (choice == "manual") {
        string content = RepositoryStorage::readFile(full);
        if (content.find("<<<<<<<") != string::npos ||
            content.find("=======") != string::npos ||
            content.find(">>>>>>>") != string::npos) {
            throw ConflictNotResolvableException("Conflict markers remain");
        }
        RepositoryStorage::writeFile(repo.workingDir + "/.mygit/staging/" + filePath, content);
        string hash = Hasher::hashBlob(content);
        StagingEntry e(filePath, ChangeType::MODIFIED, hash);
        if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
        repo.stagingArea.insert(e);
    } else {
        throw InvalidArgumentException("Use --use ours|theirs|manual");
    }

    repo.mergeState.conflictFiles.remove(filePath);
    RepositoryStorage::saveStaging(repo);
    RepositoryStorage::saveMergeState(repo);

    if (repo.mergeState.conflictFiles.isEmpty()) {
        string srcBranch = repo.mergeState.sourceBranch;
        repo.mergeInProgress = false;
        repo.mergeState = MergeState();
        RepositoryStorage::saveMergeState(repo);
        string msg = "Merge branch '" + srcBranch + "' into '" + repo.headRef + "'";
        Commit c = CommitService::createCommit(repo, msg);
        cout << "[" << repo.headRef << " " << c.hash.substr(0, 7) << "] " << msg << "\n";
    }
}

void MergeService::revert(Repository& repo, const string& commitId) {
    if (repo.detached) throw DetachedHeadException();
    if (repo.mergeInProgress) throw MergeInProgressException();
    if (!repo.stagingArea.isEmpty()) throw WorkingTreeNotCleanException();

    const Commit* target = repo.commitIndex.find(Commit(commitId, "", "", "", 0, ""));
    if (!target) throw CommitNotFoundException();

    string cur = repo.headCommit;
    bool isAncestor = false;
    while (!cur.empty()) {
        if (cur == commitId) { isAncestor = true; break; }
        const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
        if (!c) break;
        cur = c->parentHash;
    }
    if (!isAncestor) throw InvalidArgumentException("Commit not in current branch history");

    const Commit* head = repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    const Commit* parent = target->parentHash.empty() ? nullptr
                          : repo.commitIndex.find(Commit(target->parentHash, "", "", "", 0, ""));

    for (size_t i = 0; i < target->files.size(); ++i) {
        const TrackedFile& tf = target->files.get(i);
        const TrackedFile* hf = findFile(head, tf.path);
        if (!hf || hf->hash != tf.hash) throw WorkingTreeNotCleanException("File changed after commit: " + tf.path);
    }

    if (parent) {
        for (size_t i = 0; i < parent->files.size(); ++i) {
            const TrackedFile& pf = parent->files.get(i);
            const TrackedFile* tff = findFile(target, pf.path);
            if (tff && tff->hash != pf.hash) {
                string content = readBlob(repo, parent->hash, pf);
                string dst = repo.workingDir + "/" + pf.path;
                RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(dst));
                RepositoryStorage::writeFile(dst, content);
                RepositoryStorage::writeFile(repo.workingDir + "/.mygit/staging/" + pf.path, content);
                StagingEntry e(pf.path, ChangeType::MODIFIED, pf.hash);
                if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
                repo.stagingArea.insert(e);
            }
        }
    }

    for (size_t i = 0; i < target->files.size(); ++i) {
        const TrackedFile& tf = target->files.get(i);
        const TrackedFile* pf = findFile(parent, tf.path);
        if (!pf) {
            string dst = repo.workingDir + "/" + tf.path;
            if (fs::exists(dst)) fs::remove(dst);
            StagingEntry e(tf.path, ChangeType::DELETED, "");
            if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
            repo.stagingArea.insert(e);
        }
    }

    if (parent) {
        for (size_t i = 0; i < parent->files.size(); ++i) {
            const TrackedFile& pf = parent->files.get(i);
            if (!findFile(target, pf.path)) {
                string content = readBlob(repo, parent->hash, pf);
                string dst = repo.workingDir + "/" + pf.path;
                RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(dst));
                RepositoryStorage::writeFile(dst, content);
                RepositoryStorage::writeFile(repo.workingDir + "/.mygit/staging/" + pf.path, content);
                StagingEntry e(pf.path, ChangeType::ADDED, pf.hash);
                if (repo.stagingArea.search(e)) repo.stagingArea.remove(e);
                repo.stagingArea.insert(e);
            }
        }
    }

    RepositoryStorage::saveStaging(repo);
    string msg = "Revert \"" + target->message + "\"";
    Commit c = CommitService::createCommit(repo, msg);
    cout << "[" << repo.headRef << " " << c.hash.substr(0, 7) << "] " << msg << "\n";
}