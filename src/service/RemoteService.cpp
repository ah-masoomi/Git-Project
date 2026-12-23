#include "service/RemoteService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include "datastructures/MyArrayList.hpp"
#include <filesystem>
#include <sstream>
#include <iostream>

using namespace std;
namespace fs = std::filesystem;

namespace {

void ensureRemoteRepo(const string& remotePath) {
    if (!RepositoryStorage::exists(remotePath + "/.mygit")) {
        RepositoryStorage::ensureDirectory(remotePath + "/.mygit/commits");
        RepositoryStorage::ensureDirectory(remotePath + "/.mygit/refs/heads");
        RepositoryStorage::ensureDirectory(remotePath + "/.mygit/pull-requests");
    }
}

}

void RemoteService::setRemote(Repository& repo, const string& remotePath) {
    repo.config.remotePath = remotePath;
    RepositoryStorage::saveConfig(repo);
}

void RemoteService::push(Repository& repo, const string& branchName) {
    if (!repo.config.hasRemote()) throw RemoteNotConfiguredException();
    if (!repo.branches.hasBranch(branchName)) throw BranchNotFoundException();

    string remote = repo.config.remotePath;
    ensureRemoteRepo(remote);

    string localHead = repo.branches.getBranchHead(branchName);
    if (localHead.empty()) throw NoCommitsException();

    string remoteRefPath = remote + "/.mygit/refs/heads/" + branchName;
    string remoteHead = RepositoryStorage::exists(remoteRefPath)
                        ? RepositoryStorage::readFile(remoteRefPath) : "";

    if (!remoteHead.empty()) {
        if (remoteHead == localHead) {
            cout << "Everything up-to-date\n";
            return;
        }
        bool found = false;
        string cur = localHead;
        while (!cur.empty()) {
            if (cur == remoteHead) { found = true; break; }
            const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
            if (!c) break;
            cur = c->parentHash;
        }
        if (!found) throw PushRejectedException();
    }

    MyArrayList<string> toCopy;
    string cur = localHead;
    while (!cur.empty() && cur != remoteHead) {
        toCopy.add(cur);
        const Commit* c = repo.commitIndex.find(Commit(cur, "", "", "", 0, ""));
        if (!c) break;
        cur = c->parentHash;
    }

    for (size_t i = 0; i < toCopy.size(); ++i) {
        string id = toCopy.get(i);
        string src = repo.workingDir + "/.mygit/commits/" + id;
        string dst = remote + "/.mygit/commits/" + id;
        if (RepositoryStorage::exists(dst)) continue;
        RepositoryStorage::ensureDirectory(dst + "/files");
        RepositoryStorage::copyFile(src + "/meta.txt", dst + "/meta.txt");
        MyArrayList<string> files = RepositoryStorage::walkFiles(src + "/files");
        for (size_t j = 0; j < files.size(); ++j) {
            string p = files.get(j);
            string rel = p.substr(p.find("/files/") + 7);
            string targetFile = dst + "/files/" + rel;
            RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(targetFile));
            RepositoryStorage::copyFile(p, targetFile);
        }
    }

    RepositoryStorage::writeFile(remoteRefPath, localHead);
    cout << "Pushed " << branchName << " to remote\n";
}

void RemoteService::pull(Repository& repo, const string& branchName) {
    if (!repo.config.hasRemote()) throw RemoteNotConfiguredException();
    if (!repo.stagingArea.isEmpty()) throw WorkingTreeNotCleanException();

    string remote = repo.config.remotePath;
    string remoteRefPath = remote + "/.mygit/refs/heads/" + branchName;
    if (!RepositoryStorage::exists(remoteRefPath)) throw PullRejectedException("Remote branch not found");

    string remoteHead = RepositoryStorage::readFile(remoteRefPath);
    if (remoteHead.empty()) throw PullRejectedException("Remote branch is empty");

    string localHead = repo.branches.hasBranch(branchName) ? repo.branches.getBranchHead(branchName) : "";
    if (localHead == remoteHead) {
        cout << "Already up to date\n";
        return;
    }

    MyArrayList<string> toLoad;
    string cur = remoteHead;
    while (!cur.empty() && cur != localHead) {
        toLoad.add(cur);
        string metaPath = remote + "/.mygit/commits/" + cur + "/meta.txt";
        if (!RepositoryStorage::exists(metaPath)) break;
        string meta = RepositoryStorage::readFile(metaPath);
        string parent;
        istringstream iss(meta);
        string line;
        while (getline(iss, line)) {
            if (line.rfind("parent=", 0) == 0) { parent = line.substr(7); break; }
        }
        cur = parent;
    }

    for (int i = static_cast<int>(toLoad.size()) - 1; i >= 0; --i) {
        string id = toLoad.get(static_cast<size_t>(i));
        string src = remote + "/.mygit/commits/" + id;
        string dst = repo.workingDir + "/.mygit/commits/" + id;
        if (!RepositoryStorage::exists(dst)) {
            RepositoryStorage::ensureDirectory(dst + "/files");
            RepositoryStorage::copyFile(src + "/meta.txt", dst + "/meta.txt");
            MyArrayList<string> files = RepositoryStorage::walkFiles(src + "/files");
            for (size_t j = 0; j < files.size(); ++j) {
                string p = files.get(j);
                string rel = p.substr(p.find("/files/") + 7);
                string targetFile = dst + "/files/" + rel;
                RepositoryStorage::ensureDirectory(RepositoryStorage::parentPath(targetFile));
                RepositoryStorage::copyFile(p, targetFile);
            }
        }
    }

    RepositoryStorage::writeFile(repo.workingDir + "/.mygit/refs/heads/" + branchName, remoteHead);
    repo = RepositoryStorage::load(repo.workingDir);
    cout << "Pulled " << branchName << " from remote\n";
}

void RemoteService::cloneRepo(const string& remotePath, const string& localPath) {
    if (RepositoryStorage::exists(localPath)) throw RepositoryAlreadyExistsException("Local path exists");
    RepositoryStorage::ensureDirectory(localPath);
    fs::copy(remotePath + "/.mygit", localPath + "/.mygit", fs::copy_options::recursive);
    RepositoryStorage::writeFile(localPath + "/.mygit/config", "remote=" + remotePath + "\n");
    cout << "Cloned into " << localPath << "\n";
}

void RemoteService::pullRequest(Repository& repo, const MyArrayList<string>& args) {
    if (!repo.config.hasRemote()) throw RemoteNotConfiguredException();
    string remote = repo.config.remotePath;
    ensureRemoteRepo(remote);
    string prDir = remote + "/.mygit/pull-requests";
    RepositoryStorage::ensureDirectory(prDir);

    if (args.size() < 2) { cout << "Usage: git pull-request ...\n"; return; }

    if (args.get(1) == "--list") {
        MyArrayList<string> files = RepositoryStorage::listFiles(prDir);
        for (size_t i = 0; i < files.size(); ++i) {
            string f = files.get(i);
            cout << RepositoryStorage::fileName(f) << ": " << RepositoryStorage::readFile(f) << "\n";
        }
        return;
    }

    if (args.get(1) == "--accept" && args.size() >= 3) {
        string id = args.get(2);
        string path = prDir + "/" + id + ".pr";
        if (!RepositoryStorage::exists(path)) throw InvalidArgumentException("PR not found");
        string content = RepositoryStorage::readFile(path);
        string src, tgt;
        istringstream iss(content);
        string line;
        while (getline(iss, line)) {
            if (line.rfind("source=", 0) == 0) src = line.substr(7);
            if (line.rfind("target=", 0) == 0) tgt = line.substr(7);
        }
        string srcRef = remote + "/.mygit/refs/heads/" + src;
        string tgtRef = remote + "/.mygit/refs/heads/" + tgt;
        if (!RepositoryStorage::exists(srcRef) || !RepositoryStorage::exists(tgtRef)) throw InvalidArgumentException("Missing branch");
        string srcHead = RepositoryStorage::readFile(srcRef);
        string tgtHead = RepositoryStorage::readFile(tgtRef);
        RepositoryStorage::writeFile(tgtRef, srcHead);
        RepositoryStorage::writeFile(path, "status=MERGED\n");
        cout << "Accepted PR " << id << " (" << tgtHead << " -> " << srcHead << ")\n";
        return;
    }

    if (args.get(1) == "--reject" && args.size() >= 3) {
        string id = args.get(2);
        string path = prDir + "/" + id + ".pr";
        if (!RepositoryStorage::exists(path)) throw InvalidArgumentException("PR not found");
        RepositoryStorage::writeFile(path, "status=REJECTED\n");
        cout << "Rejected PR " << id << "\n";
        return;
    }

    if (args.size() >= 4) {
        string src = args.get(1);
        string tgt = args.get(2);
        string title = args.get(3);
        string id = "1";
        MyArrayList<string> files = RepositoryStorage::listFiles(prDir);
        for (size_t i = 0; i < files.size(); ++i) {
            string f = RepositoryStorage::readFile(files.get(i));
            if (f.find("status=OPEN") != string::npos) {
                cout << "An OPEN PR already exists\n";
                return;
            }
        }
        ostringstream oss;
        oss << "title=" << title << "\n";
        oss << "source=" << src << "\n";
        oss << "target=" << tgt << "\n";
        oss << "status=OPEN\n";
        RepositoryStorage::writeFile(prDir + "/" + id + ".pr", oss.str());
        cout << "Created PR " << id << ": " << title << "\n";
        return;
    }

    cout << "Invalid pull-request usage\n";
}