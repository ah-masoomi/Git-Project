#include "service/BranchService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include "algorithms/Hasher.hpp"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

namespace {

bool isValidBranchName(const std::string& name) {
    if (name.empty()) return false;
    for (std::size_t i = 0; i < name.size(); ++i) {
        char c = name[i];
        bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') ||
                  (c >= '0' && c <= '9') || c == '-' || c == '_';
        if (!ok) return false;
    }
    return true;
}

bool isWorkingTreeClean(const Repository& repo) {
    if (!repo.stagingArea.isEmpty()) return false;
    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    for (const auto& entry : fs::recursive_directory_iterator(repo.workingDir)) {
        if (!entry.is_regular_file()) continue;
        std::string p = RepositoryStorage::normalizePath(entry.path().string());
        std::string r = RepositoryStorage::normalizePath(repo.workingDir);
        if (p.rfind(r, 0) == 0) p = p.substr(r.size());
        if (!p.empty() && p[0] == '/') p = p.substr(1);
        if (p.rfind(".mygit", 0) == 0) continue;

        if (!head) return false;
        bool found = false;
        for (std::size_t i = 0; i < head->files.size(); ++i) {
            if (head->files.get(i).path == p) {
                std::string content = RepositoryStorage::readFile(entry.path().string());
                if (Hasher::hashBlob(content) == head->files.get(i).hash) found = true;
                break;
            }
        }
        if (!found) return false;
    }
    return true;
}

void clearTrackedFiles(Repository& repo) {
    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    if (!head) return;
    for (std::size_t i = 0; i < head->files.size(); ++i) {
        std::string full = repo.workingDir + "/" + head->files.get(i).path;
        if (fs::exists(full)) fs::remove(full);
    }
}

void checkoutCommitFiles(Repository& repo, const std::string& commitId) {
    const Commit* c = repo.commitIndex.find(Commit(commitId, "", "", "", 0, ""));
    if (!c) throw CommitNotFoundException("Commit not found: " + commitId);
    for (std::size_t i = 0; i < c->files.size(); ++i) {
        const TrackedFile& tf = c->files.get(i);
        std::string srcCommit = tf.sourceCommitId.empty() ? commitId : tf.sourceCommitId;
        std::string src = repo.workingDir + "/.mygit/commits/" + srcCommit + "/files/" + tf.path;
        std::string dst = repo.workingDir + "/" + tf.path;
        RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(dst));
        RepositoryStorage::copyFile(src, dst);
    }
}

}

void BranchService::createBranch(Repository& repo, const std::string& branchName) {
    if (!isValidBranchName(branchName)) throw InvalidBranchNameException();
    if (repo.detached) throw DetachedHeadException();
    if (repo.headCommit.empty()) throw NoCommitsException();
    if (repo.branches.hasBranch(branchName)) throw BranchAlreadyExistsException();

    repo.branches.addBranch(branchName, repo.headRef, repo.headCommit);
    repo.refTable.setRef(branchName, repo.headCommit);
    RepositoryStorage::writeFile(repo.workingDir + "/.mygit/refs/heads/" + branchName, repo.headCommit);
    RepositoryStorage::saveBranchTree(repo);
    RepositoryStorage::saveRefs(repo);
}

void BranchService::listBranches(const Repository& repo) {
    MyArrayList<std::string> names = repo.branches.getAllBranchNames();
    for (std::size_t i = 0; i < names.size(); ++i) {
        if (names.get(i) == repo.headRef && !repo.detached) {
            std::cout << "* " << names.get(i) << "\n";
        } else {
            std::cout << "  " << names.get(i) << "\n";
        }
    }
}

void BranchService::checkout(Repository& repo, const std::string& target) {
    if (repo.mergeInProgress) throw MergeInProgressException();
    if (!isWorkingTreeClean(repo)) throw WorkingTreeNotCleanException();

    if (repo.branches.hasBranch(target)) {
        std::string branchHead = repo.branches.getBranchHead(target);
        clearTrackedFiles(repo);
        if (!branchHead.empty()) checkoutCommitFiles(repo, branchHead);
        repo.headRef = target;
        repo.headCommit = branchHead;
        repo.detached = false;
        RepositoryStorage::saveHead(repo);
        std::cout << "Switched to branch '" << target << "'\n";
        return;
    }

    const Commit* c = repo.commitIndex.find(Commit(target, "", "", "", 0, ""));
    if (!c) throw CommitNotFoundException("Branch or commit not found: " + target);

    clearTrackedFiles(repo);
    checkoutCommitFiles(repo, target);
    repo.headCommit = target;
    repo.detached = true;
    RepositoryStorage::saveHead(repo);
    std::cout << "HEAD detached at " << target << "\n";
}