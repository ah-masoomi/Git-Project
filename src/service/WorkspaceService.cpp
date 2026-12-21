#include "service/WorkspaceService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "algorithms/Hasher.hpp"
#include "core/VcsExceptions.hpp"
#include <iostream>
#include <filesystem>

namespace fs = std::filesystem;

namespace {

std::string normalizeRel(const std::string& root, const std::string& full) {
    std::string r = RepositoryStorage::normalizePath(root);
    std::string f = RepositoryStorage::normalizePath(full);
    if (f.rfind(r, 0) == 0) {
        f = f.substr(r.size());
        if (!f.empty() && f[0] == '/') f = f.substr(1);
    }
    return f;
}

const TrackedFile* findInCommit(const Commit* commit, const std::string& path) {
    if (!commit) return nullptr;
    for (std::size_t i = 0; i < commit->files.size(); ++i) {
        if (commit->files.get(i).path == path) return &commit->files.get(i);
    }
    return nullptr;
}

}

void WorkspaceService::addPath(Repository& repo, const std::string& targetPath) {
    std::string full = targetPath;
    if (targetPath != ".") {
        full = repo.workingDir + "/" + targetPath;
    } else {
        full = repo.workingDir;
    }

    MyArrayList<std::string> files;
    if (fs::is_directory(full)) {
        for (const auto& entry : fs::recursive_directory_iterator(full)) {
            if (!entry.is_regular_file()) continue;
            std::string rel = normalizeRel(repo.workingDir, entry.path().string());
            if (rel.rfind(".mygit", 0) == 0) continue;
            files.add(rel);
        }
    } else if (fs::is_regular_file(full)) {
        std::string rel = normalizeRel(repo.workingDir, full);
        if (rel.rfind(".mygit", 0) != 0) files.add(rel);
    } else {
        throw PathNotFoundException("Path not found: " + targetPath);
    }

    const Commit* headCommit = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));

    for (std::size_t i = 0; i < files.size(); ++i) {
        std::string rel = files.get(i);
        std::string content = RepositoryStorage::readFile(repo.workingDir + "/" + rel);
        std::string hash = Hasher::hashBlob(content);
        const TrackedFile* prev = findInCommit(headCommit, rel);
        if (prev && prev->hash == hash) {
            StagingEntry key(rel, ChangeType::ADDED, "");
            if (repo.stagingArea.search(key)) repo.stagingArea.remove(key);
            continue;
        }
        std::string stagedFile = repo.workingDir + "/.mygit/staging/" + rel;
        RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(stagedFile));
        RepositoryStorage::copyFile(repo.workingDir + "/" + rel, stagedFile);
        ChangeType type = prev ? ChangeType::MODIFIED : ChangeType::ADDED;
        StagingEntry entry(rel, type, hash);
        if (repo.stagingArea.search(entry)) repo.stagingArea.remove(entry);
        repo.stagingArea.insert(entry);
    }

    const Commit* head = headCommit;
    if (head) {
        for (std::size_t i = 0; i < head->files.size(); ++i) {
            const TrackedFile& tf = head->files.get(i);
            if (!fs::exists(repo.workingDir + "/" + tf.path)) {
                StagingEntry del(tf.path, ChangeType::DELETED, "");
                if (repo.stagingArea.search(del)) repo.stagingArea.remove(del);
                repo.stagingArea.insert(del);
            }
        }
    }

    RepositoryStorage::saveStaging(repo);
}

void WorkspaceService::removeFile(Repository& repo, const std::string& filePath) {
    std::string full = repo.workingDir + "/" + filePath;
    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    bool tracked = findInCommit(head, filePath) != nullptr;
    bool staged = repo.stagingArea.search(StagingEntry(filePath, ChangeType::ADDED, ""));
    if (!tracked && !staged) {
        throw PathNotFoundException("File not tracked: " + filePath);
    }
    if (fs::exists(full)) fs::remove(full);
    StagingEntry del(filePath, ChangeType::DELETED, "");
    if (repo.stagingArea.search(del)) repo.stagingArea.remove(del);
    if (tracked) repo.stagingArea.insert(del);
    RepositoryStorage::saveStaging(repo);
}

MyArrayList<std::string> WorkspaceService::lsFiles(const Repository& repo) {
    MyArrayList<std::string> result;
    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    if (head) {
        for (std::size_t i = 0; i < head->files.size(); ++i) {
            result.add(head->files.get(i).path);
        }
    }
    MyArrayList<StagingEntry> staged = repo.stagingArea.inorder();
    for (std::size_t i = 0; i < staged.size(); ++i) {
        if (staged.get(i).type == ChangeType::DELETED) {
            result.remove(staged.get(i).path);
        } else if (!result.contains(staged.get(i).path)) {
            result.add(staged.get(i).path);
        }
    }
    return result;
}

void WorkspaceService::printStatus(const Repository& repo) {
    std::cout << "On branch " << (repo.detached ? repo.headCommit : repo.headRef) << "\n";
    if (repo.mergeInProgress) {
        std::cout << "Merge in progress\n";
    }

    MyArrayList<StagingEntry> staged = repo.stagingArea.inorder();
    MyArrayList<std::string> stagedPaths;

    if (!staged.isEmpty()) {
        std::cout << "Staged:\n";
        for (std::size_t i = 0; i < staged.size(); ++i) {
            const StagingEntry& e = staged.get(i);
            std::string label = (e.type == ChangeType::ADDED) ? "new file" :
                                (e.type == ChangeType::MODIFIED) ? "modified" : "deleted";
            std::cout << "  " << label << ": " << e.path << "\n";
            stagedPaths.add(e.path);
        }
    }

    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));

    MyArrayList<std::string> modifiedList;
    MyArrayList<std::string> deletedList;
    MyArrayList<std::string> untrackedList;

    if (head) {
        for (std::size_t i = 0; i < head->files.size(); ++i) {
            const TrackedFile& tf = head->files.get(i);
            std::string full = repo.workingDir + "/" + tf.path;
            if (!fs::exists(full)) {
                bool inStaging = false;
                for (std::size_t j = 0; j < staged.size(); ++j) {
                    if (staged.get(j).path == tf.path && staged.get(j).type == ChangeType::DELETED) inStaging = true;
                }
                if (!inStaging) deletedList.add(tf.path);
            } else {
                std::string content = RepositoryStorage::readFile(full);
                std::string hash = Hasher::hashBlob(content);
                bool stagedHashMatches = false;
                for (std::size_t j = 0; j < staged.size(); ++j) {
                    if (staged.get(j).path == tf.path && staged.get(j).hash == hash) stagedHashMatches = true;
                }
                if (stagedHashMatches) continue;
                if (hash != tf.hash) modifiedList.add(tf.path);
            }
        }
    }

    MyArrayList<std::string> allFiles;
    for (const auto& entry : fs::recursive_directory_iterator(repo.workingDir)) {
        if (!entry.is_regular_file()) continue;
        std::string rel = normalizeRel(repo.workingDir, entry.path().string());
        if (rel.rfind(".mygit", 0) == 0) continue;
        allFiles.add(rel);
    }

    for (std::size_t i = 0; i < allFiles.size(); ++i) {
        std::string rel = allFiles.get(i);
        bool inHead = findInCommit(head, rel) != nullptr;
        bool inStaging = false;
        for (std::size_t j = 0; j < staged.size(); ++j) {
            if (staged.get(j).path == rel) inStaging = true;
        }
        if (!inHead && !inStaging) untrackedList.add(rel);
    }

    if (!modifiedList.isEmpty()) {
        std::cout << "Modified:\n";
        for (std::size_t i = 0; i < modifiedList.size(); ++i) std::cout << "  " << modifiedList.get(i) << "\n";
    }
    if (!deletedList.isEmpty()) {
        std::cout << "Deleted:\n";
        for (std::size_t i = 0; i < deletedList.size(); ++i) std::cout << "  " << deletedList.get(i) << "\n";
    }
    if (!untrackedList.isEmpty()) {
        std::cout << "Untracked:\n";
        for (std::size_t i = 0; i < untrackedList.size(); ++i) std::cout << "  " << untrackedList.get(i) << "\n";
    }
}

void WorkspaceService::restore(Repository& repo, const std::string& filePath, bool stagedOnly) {
    if (stagedOnly) {
        StagingEntry key(filePath, ChangeType::ADDED, "");
        if (!repo.stagingArea.search(key)) throw PathNotFoundException("Not staged: " + filePath);
        repo.stagingArea.remove(key);
        std::string stagedFile = repo.workingDir + "/.mygit/staging/" + filePath;
        if (fs::exists(stagedFile)) RepositoryStorage::deleteFile(stagedFile);
        RepositoryStorage::saveStaging(repo);
        return;
    }

    std::string stagedFile = repo.workingDir + "/.mygit/staging/" + filePath;
    if (fs::exists(stagedFile)) {
        RepositoryStorage::copyFile(stagedFile, repo.workingDir + "/" + filePath);
        return;
    }

    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));
    const TrackedFile* tf = findInCommit(head, filePath);
    if (!tf) throw PathNotFoundException("File not found in HEAD or staging: " + filePath);

    std::string srcCommit = tf->sourceCommitId.empty() ? repo.headCommit : tf->sourceCommitId;
    std::string srcFile = repo.workingDir + "/.mygit/commits/" + srcCommit + "/files/" + filePath;
    RepositoryStorage::copyFile(srcFile, repo.workingDir + "/" + filePath);
}

void WorkspaceService::restoreAll(Repository& repo, bool stagedOnly) {
    MyArrayList<StagingEntry> staged = repo.stagingArea.inorder();
    for (std::size_t i = 0; i < staged.size(); ++i) {
        restore(repo, staged.get(i).path, stagedOnly);
    }
}