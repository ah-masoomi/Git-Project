#include "service/CommitService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "algorithms/Hasher.hpp"
#include "core/VcsExceptions.hpp"
#include <ctime>
#include <utility>

Commit CommitService::createCommit(Repository& repo, const std::string& message) {
    if (!repo.config.isRegistered()) throw AuthorNotRegisteredException();
    if (repo.detached) throw DetachedHeadException();
    if (repo.mergeInProgress) throw MergeInProgressException();
    if (repo.stagingArea.isEmpty()) throw StagingEmptyException();

    const Commit* head = repo.headCommit.empty() ? nullptr : repo.commitIndex.find(Commit(repo.headCommit, "", "", "", 0, ""));

    MyArrayList<TrackedFile> newFiles;
    if (head) {
        for (std::size_t i = 0; i < head->files.size(); ++i) newFiles.add(head->files.get(i));
    }

    MyArrayList<StagingEntry> staged = repo.stagingArea.inorder();
    for (std::size_t i = 0; i < staged.size(); ++i) {
        const StagingEntry& e = staged.get(i);
        if (e.type == ChangeType::DELETED) {
            for (std::size_t j = 0; j < newFiles.size(); ++j) {
                if (newFiles.get(j).path == e.path) {
                    newFiles.removeAt(j);
                    break;
                }
            }
        } else {
            const TrackedFile* prev = nullptr;
            if (head) {
                for (std::size_t j = 0; j < head->files.size(); ++j) {
                    if (head->files.get(j).path == e.path) { prev = &head->files.get(j); break; }
                }
            }
            TrackedFile tf;
            tf.path = e.path;
            tf.hash = e.hash;
            if (prev && !prev->sourceCommitId.empty()) {
                tf.sourceCommitId = prev->sourceCommitId;
            } else if (prev && prev->hash == e.hash) {
                tf.sourceCommitId = repo.headCommit;
            } else {
                tf.sourceCommitId = "";
            }
            bool replaced = false;
            for (std::size_t j = 0; j < newFiles.size(); ++j) {
                if (newFiles.get(j).path == e.path) { newFiles.set(j, tf); replaced = true; break; }
            }
            if (!replaced) newFiles.add(tf);
        }
    }

    MyArrayList<std::pair<std::string, std::string>> pairs;
    for (std::size_t i = 0; i < newFiles.size(); ++i) {
        pairs.add(std::make_pair(newFiles.get(i).path, newFiles.get(i).hash));
    }

    std::int64_t ts = static_cast<std::int64_t>(std::time(nullptr));
    std::string parent = repo.headCommit;
    std::string author = repo.config.userName + " <" + repo.config.userEmail + ">";
    std::string hash = Hasher::hashCommit(parent, pairs, author, ts, message);

    Commit commit(hash, parent, repo.config.userName, repo.config.userEmail, ts, message);
    for (std::size_t i = 0; i < newFiles.size(); ++i) commit.files.add(newFiles.get(i));

    std::string commitDir = repo.workingDir + "/.mygit/commits/" + hash + "/files";
    RepositoryStorage::ensureDirectory(commitDir);

    for (std::size_t i = 0; i < commit.files.size(); ++i) {
        TrackedFile& tf = commit.files.get(i);
        if (tf.sourceCommitId.empty()) {
            RepositoryStorage::copyFile(repo.workingDir + "/.mygit/staging/" + tf.path, commitDir + "/" + tf.path);
        }
    }

    RepositoryStorage::writeCommitMetadata(repo.workingDir, commit);
    repo.commitIndex.insert(commit);

    if (!repo.branches.hasBranch(repo.headRef)) repo.branches.addBranch(repo.headRef, "", "");
    repo.branches.addCommitToBranch(repo.headRef, hash);
    repo.refTable.setRef(repo.headRef, hash);
    repo.headCommit = hash;

    RepositoryStorage::writeFile(repo.workingDir + "/.mygit/refs/heads/" + repo.headRef, hash);
    RepositoryStorage::saveRefs(repo);
    RepositoryStorage::saveBranchTree(repo);
    RepositoryStorage::saveHead(repo);

    repo.stagingArea.clear();
    RepositoryStorage::saveStaging(repo);

    return commit;
}