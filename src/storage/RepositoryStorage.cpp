#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include <fstream>
#include <sstream>
#include <iostream>

using namespace std;
namespace fs = std::filesystem;

const string RepositoryStorage::MYGIT_DIR = ".mygit";
const string RepositoryStorage::HEAD_FILE = ".mygit/HEAD";
const string RepositoryStorage::CONFIG_FILE = ".mygit/config";
const string RepositoryStorage::MERGE_STATE_FILE = ".mygit/MERGE_STATE";
const string RepositoryStorage::STAGING_DIR = ".mygit/staging";
const string RepositoryStorage::REFS_DIR = ".mygit/refs";
const string RepositoryStorage::HEADS_DIR = ".mygit/refs/heads";
const string RepositoryStorage::COMMITS_DIR = ".mygit/commits";
const string RepositoryStorage::PULL_REQUESTS_DIR = ".mygit/pull-requests";

void RepositoryStorage::initDirectories(const string& rootPath) {
    try {
        fs::create_directories(rootPath + "/.mygit");
        fs::create_directories(rootPath + "/.mygit/staging");
        fs::create_directories(rootPath + "/.mygit/commits");
        fs::create_directories(rootPath + "/.mygit/refs/heads");
        fs::create_directories(rootPath + "/.mygit/pull-requests");
    } catch (const exception& e) {
        throw FileIOException(string("Failed to initialize directories: ") + e.what());
    }
}

bool RepositoryStorage::exists(const string& path) {
    return fs::exists(path);
}

string RepositoryStorage::readFile(const string& path) {
    ifstream in(path, ios::binary);
    if (!in.is_open()) throw FileIOException("Cannot read file: " + path);
    ostringstream oss;
    oss << in.rdbuf();
    return oss.str();
}

void RepositoryStorage::writeFile(const string& path, const string& content) {
    ofstream out(path, ios::binary | ios::trunc);
    if (!out.is_open()) throw FileIOException("Cannot write file: " + path);
    out << content;
    out.close();
}

void RepositoryStorage::appendFile(const string& path, const string& content) {
    ofstream out(path, ios::binary | ios::app);
    if (!out.is_open()) throw FileIOException("Cannot append file: " + path);
    out << content;
    out.close();
}

void RepositoryStorage::deleteFile(const string& path) {
    error_code ec;
    fs::remove(path, ec);
    if (ec) throw FileIOException("Cannot delete file: " + path);
}

void RepositoryStorage::copyFile(const string& src, const string& dst) {
    try {
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
    } catch (const exception& e) {
        throw FileIOException(string("Cannot copy file: ") + e.what());
    }
}

void RepositoryStorage::ensureDirectory(const string& path) {
    try {
        fs::create_directories(path);
    } catch (const exception& e) {
        throw FileIOException(string("Cannot create directory: ") + e.what());
    }
}

void RepositoryStorage::removeDirectoryRecursive(const string& path) {
    error_code ec;
    fs::remove_all(path, ec);
    if (ec) throw FileIOException("Cannot remove directory: " + path);
}

MyArrayList<string> RepositoryStorage::listFiles(const string& dirPath) {
    MyArrayList<string> result;
    try {
        for (const auto& entry : fs::directory_iterator(dirPath)) {
            result.add(entry.path().string());
        }
    } catch (const exception& e) {
        throw FileIOException(string("Cannot list directory: ") + e.what());
    }
    return result;
}

MyArrayList<string> RepositoryStorage::walkFiles(const string& dirPath) {
    MyArrayList<string> result;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
            if (entry.is_regular_file()) {
                result.add(entry.path().string());
            }
        }
    } catch (const exception& e) {
        throw FileIOException(string("Cannot walk directory: ") + e.what());
    }
    return result;
}

string RepositoryStorage::normalizePath(const string& path) {
    string p = path;
    for (size_t i = 0; i < p.size(); ++i) {
        if (p[i] == '\\') p[i] = '/';
    }
    return p;
}

string RepositoryStorage::joinPath(const string& a, const string& b) {
    if (a.empty()) return b;
    if (a.back() == '/') return a + b;
    return a + "/" + b;
}

string RepositoryStorage::parentPath(const string& path) {
    size_t pos = path.find_last_of("/\\");
    if (pos == string::npos) return "";
    return path.substr(0, pos);
}

string RepositoryStorage::fileName(const string& path) {
    size_t pos = path.find_last_of("/\\");
    if (pos == string::npos) return path;
    return path.substr(pos + 1);
}

void RepositoryStorage::writeCommitMetadata(const string& rootPath, const Commit& commit) {
    string dir = rootPath + "/.mygit/commits/" + commit.hash;
    ensureDirectory(dir);
    ensureDirectory(dir + "/files");

    ostringstream oss;
    oss << "hash=" << commit.hash << "\n";
    oss << "parent=" << commit.parentHash << "\n";
    oss << "authorName=" << commit.authorName << "\n";
    oss << "authorEmail=" << commit.authorEmail << "\n";
    oss << "timestamp=" << commit.timestamp << "\n";
    oss << "message=" << commit.message << "\n";
    oss << "files:\n";
    for (size_t i = 0; i < commit.files.size(); ++i) {
        const TrackedFile& tf = commit.files.get(i);
        oss << tf.path << "|" << tf.hash << "|" << tf.sourceCommitId << "\n";
    }
    writeFile(dir + "/meta.txt", oss.str());
}

void RepositoryStorage::saveCommit(const Repository& repo, const Commit& commit) {
    writeCommitMetadata(repo.workingDir, commit);
}

void RepositoryStorage::saveConfig(const Repository& repo) {
    ostringstream oss;
    oss << "name=" << repo.config.userName << "\n";
    oss << "email=" << repo.config.userEmail << "\n";
    oss << "remote=" << repo.config.remotePath << "\n";
    writeFile(repo.workingDir + "/.mygit/config", oss.str());
}

void RepositoryStorage::saveHead(const Repository& repo) {
    string content = repo.detached ? repo.headCommit : ("ref: " + repo.headRef);
    writeFile(repo.workingDir + "/.mygit/HEAD", content);
}

void RepositoryStorage::saveRefs(const Repository& repo) {
    MyArrayList<string> names = repo.refTable.getBranchNames();
    for (size_t i = 0; i < names.size(); ++i) {
        string branch = names.get(i);
        string commitId = repo.refTable.getRef(branch);
        writeFile(repo.workingDir + "/.mygit/refs/heads/" + branch, commitId);
    }
}

void RepositoryStorage::saveStaging(const Repository& repo) {
    ostringstream oss;
    MyArrayList<StagingEntry> entries = repo.stagingArea.inorder();
    for (size_t i = 0; i < entries.size(); ++i) {
        const StagingEntry& e = entries.get(i);
        oss << e.path << "|" << static_cast<int>(e.type) << "|" << e.hash << "\n";
    }
    writeFile(repo.workingDir + "/.mygit/staging/index.txt", oss.str());
}

void RepositoryStorage::saveMergeState(const Repository& repo) {
    if (!repo.mergeInProgress) {
        error_code ec;
        fs::remove(repo.workingDir + "/.mygit/MERGE_STATE", ec);
        return;
    }
    ostringstream oss;
    oss << "sourceBranch=" << repo.mergeState.sourceBranch << "\n";
    oss << "targetBranch=" << repo.mergeState.targetBranch << "\n";
    oss << "baseCommitId=" << repo.mergeState.baseCommitId << "\n";
    oss << "sourceHeadId=" << repo.mergeState.sourceHeadId << "\n";
    oss << "targetHeadId=" << repo.mergeState.targetHeadId << "\n";
    oss << "conflicts=";
    for (size_t i = 0; i < repo.mergeState.conflictFiles.size(); ++i) {
        if (i > 0) oss << ",";
        oss << repo.mergeState.conflictFiles.get(i);
    }
    oss << "\n";
    writeFile(repo.workingDir + "/.mygit/MERGE_STATE", oss.str());
}

void RepositoryStorage::saveBranchTree(const Repository& repo) {
    ostringstream oss;
    MyArrayList<string> allBranches = repo.branches.getAllBranchNames();
    for (size_t i = 0; i < allBranches.size(); ++i) {
        const Branch* b = repo.branches.getBranch(allBranches.get(i));
        if (!b) continue;
        oss << b->name << "|" << b->parentBranch << "|" << b->forkCommitId << "\n";
    }
    writeFile(repo.workingDir + "/.mygit/refs/branch_tree.txt", oss.str());
}

void RepositoryStorage::save(const Repository& repo) {
    saveConfig(repo);
    saveHead(repo);
    saveRefs(repo);
    saveStaging(repo);
    saveMergeState(repo);
    saveBranchTree(repo);
}

Repository RepositoryStorage::load(const string& rootPath) {
    Repository repo(rootPath);

    string configPath = rootPath + "/.mygit/config";
    if (exists(configPath)) {
        string content = readFile(configPath);
        istringstream iss(content);
        string line;
        while (getline(iss, line)) {
            size_t pos = line.find('=');
            if (pos == string::npos) continue;
            string key = line.substr(0, pos);
            string val = line.substr(pos + 1);
            if (key == "name") repo.config.userName = val;
            else if (key == "email") repo.config.userEmail = val;
            else if (key == "remote") repo.config.remotePath = val;
        }
    }

    string headPath = rootPath + "/.mygit/HEAD";
    if (exists(headPath)) {
        string content = readFile(headPath);
        if (content.rfind("ref: ", 0) == 0) {
            repo.detached = false;
            repo.headRef = content.substr(5);
            string refPath = rootPath + "/.mygit/refs/heads/" + repo.headRef;
            if (exists(refPath)) repo.headCommit = readFile(refPath);
        } else {
            repo.detached = true;
            repo.headCommit = content;
        }
    }

    MyArrayList<string> commitDirs = listFiles(rootPath + "/.mygit/commits");
    for (size_t i = 0; i < commitDirs.size(); ++i) {
        string metaPath = commitDirs.get(i) + "/meta.txt";
        if (!exists(metaPath)) continue;
        Commit c;
        string content = readFile(metaPath);
        istringstream iss(content);
        string line;
        bool inFiles = false;
        while (getline(iss, line)) {
            if (line == "files:") { inFiles = true; continue; }
            if (inFiles) {
                size_t p1 = line.find('|');
                if (p1 == string::npos) continue;
                size_t p2 = line.find('|', p1 + 1);
                TrackedFile tf;
                tf.path = line.substr(0, p1);
                tf.hash = line.substr(p1 + 1, p2 - p1 - 1);
                tf.sourceCommitId = (p2 == string::npos) ? "" : line.substr(p2 + 1);
                c.files.add(tf);
                continue;
            }
            size_t pos = line.find('=');
            if (pos == string::npos) continue;
            string key = line.substr(0, pos);
            string val = line.substr(pos + 1);
            if (key == "hash") c.hash = val;
            else if (key == "parent") c.parentHash = val;
            else if (key == "authorName") c.authorName = val;
            else if (key == "authorEmail") c.authorEmail = val;
            else if (key == "timestamp") c.timestamp = stoll(val);
            else if (key == "message") c.message = val;
        }
        repo.commitIndex.insert(c);
    }

    repo.branches.initialize(repo.headRef.empty() ? "main" : repo.headRef);

    string treePath = rootPath + "/.mygit/refs/branch_tree.txt";
    if (exists(treePath)) {
        string content = readFile(treePath);
        istringstream iss(content);
        string line;
        MyArrayList<string> names;
        MyArrayList<string> parents;
        MyArrayList<string> forks;
        while (getline(iss, line)) {
            size_t p1 = line.find('|');
            if (p1 == string::npos) continue;
            size_t p2 = line.find('|', p1 + 1);
            names.add(line.substr(0, p1));
            parents.add(line.substr(p1 + 1, p2 - p1 - 1));
            forks.add((p2 == string::npos) ? "" : line.substr(p2 + 1));
        }
        for (size_t i = 0; i < names.size(); ++i) {
            if (names.get(i) == repo.headRef) continue;
            repo.branches.addBranch(names.get(i), parents.get(i), forks.get(i));
        }
    }

    MyArrayList<string> refs = listFiles(rootPath + "/.mygit/refs/heads");
    for (size_t i = 0; i < refs.size(); ++i) {
        string path = refs.get(i);
        string branch = fileName(path);
        if (!repo.branches.hasBranch(branch)) continue;
        string headId = readFile(path);
        repo.refTable.setRef(branch, headId);
        if (!headId.empty() && !repo.branches.getBranchHead(branch).empty() &&
            repo.branches.getBranchHead(branch) != headId) {
            repo.branches.addCommitToBranch(branch, headId);
        }
    }

    string indexPath = rootPath + "/.mygit/staging/index.txt";
    if (exists(indexPath)) {
        string content = readFile(indexPath);
        istringstream iss(content);
        string line;
        while (getline(iss, line)) {
            if (line.empty()) continue;
            size_t p1 = line.find('|');
            size_t p2 = line.find('|', p1 + 1);
            StagingEntry e;
            e.path = line.substr(0, p1);
            e.type = static_cast<ChangeType>(stoi(line.substr(p1 + 1, p2 - p1 - 1)));
            e.hash = line.substr(p2 + 1);
            repo.stagingArea.insert(e);
        }
    }

    string mergePath = rootPath + "/.mygit/MERGE_STATE";
    if (exists(mergePath)) {
        repo.mergeInProgress = true;
        string content = readFile(mergePath);
        istringstream iss(content);
        string line;
        while (getline(iss, line)) {
            size_t pos = line.find('=');
            if (pos == string::npos) continue;
            string key = line.substr(0, pos);
            string val = line.substr(pos + 1);
            if (key == "sourceBranch") repo.mergeState.sourceBranch = val;
            else if (key == "targetBranch") repo.mergeState.targetBranch = val;
            else if (key == "baseCommitId") repo.mergeState.baseCommitId = val;
            else if (key == "sourceHeadId") repo.mergeState.sourceHeadId = val;
            else if (key == "targetHeadId") repo.mergeState.targetHeadId = val;
            else if (key == "conflicts") {
                istringstream cs(val);
                string tok;
                while (getline(cs, tok, ',')) {
                    if (!tok.empty()) repo.mergeState.conflictFiles.add(tok);
                }
            }
        }
    }

    return repo;
}