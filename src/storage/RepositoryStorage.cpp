#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

const std::string RepositoryStorage::MYGIT_DIR = ".mygit";
const std::string RepositoryStorage::HEAD_FILE = ".mygit/HEAD";
const std::string RepositoryStorage::CONFIG_FILE = ".mygit/config";
const std::string RepositoryStorage::MERGE_STATE_FILE = ".mygit/MERGE_STATE";
const std::string RepositoryStorage::STAGING_DIR = ".mygit/staging";
const std::string RepositoryStorage::REFS_DIR = ".mygit/refs";
const std::string RepositoryStorage::HEADS_DIR = ".mygit/refs/heads";
const std::string RepositoryStorage::COMMITS_DIR = ".mygit/commits";
const std::string RepositoryStorage::PULL_REQUESTS_DIR = ".mygit/pull-requests";

void RepositoryStorage::initDirectories(const std::string& rootPath) {
    try {
        fs::create_directories(rootPath + "/.mygit");
        fs::create_directories(rootPath + "/.mygit/staging");
        fs::create_directories(rootPath + "/.mygit/commits");
        fs::create_directories(rootPath + "/.mygit/refs/heads");
        fs::create_directories(rootPath + "/.mygit/pull-requests");
    } catch (const std::exception& e) {
        throw FileIOException(std::string("Failed to initialize directories: ") + e.what());
    }
}

bool RepositoryStorage::exists(const std::string& path) {
    return fs::exists(path);
}

std::string RepositoryStorage::readFile(const std::string& path) {
    std::ifstream in(path, std::ios::binary);
    if (!in.is_open()) throw FileIOException("Cannot read file: " + path);
    std::ostringstream oss;
    oss << in.rdbuf();
    return oss.str();
}

void RepositoryStorage::writeFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary | std::ios::trunc);
    if (!out.is_open()) throw FileIOException("Cannot write file: " + path);
    out << content;
    out.close();
}

void RepositoryStorage::appendFile(const std::string& path, const std::string& content) {
    std::ofstream out(path, std::ios::binary | std::ios::app);
    if (!out.is_open()) throw FileIOException("Cannot append file: " + path);
    out << content;
    out.close();
}

void RepositoryStorage::deleteFile(const std::string& path) {
    std::error_code ec;
    fs::remove(path, ec);
    if (ec) throw FileIOException("Cannot delete file: " + path);
}

void RepositoryStorage::copyFile(const std::string& src, const std::string& dst) {
    try {
        fs::copy_file(src, dst, fs::copy_options::overwrite_existing);
    } catch (const std::exception& e) {
        throw FileIOException(std::string("Cannot copy file: ") + e.what());
    }
}

void RepositoryStorage::ensureDirectory(const std::string& path) {
    try {
        fs::create_directories(path);
    } catch (const std::exception& e) {
        throw FileIOException(std::string("Cannot create directory: ") + e.what());
    }
}

void RepositoryStorage::removeDirectoryRecursive(const std::string& path) {
    std::error_code ec;
    fs::remove_all(path, ec);
    if (ec) throw FileIOException("Cannot remove directory: " + path);
}

MyArrayList<std::string> RepositoryStorage::listFiles(const std::string& dirPath) {
    MyArrayList<std::string> result;
    try {
        for (const auto& entry : fs::directory_iterator(dirPath)) {
            result.add(entry.path().string());
        }
    } catch (const std::exception& e) {
        throw FileIOException(std::string("Cannot list directory: ") + e.what());
    }
    return result;
}

MyArrayList<std::string> RepositoryStorage::walkFiles(const std::string& dirPath) {
    MyArrayList<std::string> result;
    try {
        for (const auto& entry : fs::recursive_directory_iterator(dirPath)) {
            if (entry.is_regular_file()) {
                result.add(entry.path().string());
            }
        }
    } catch (const std::exception& e) {
        throw FileIOException(std::string("Cannot walk directory: ") + e.what());
    }
    return result;
}

std::string RepositoryStorage::normalizePath(const std::string& path) {
    std::string p = path;
    for (std::size_t i = 0; i < p.size(); ++i) {
        if (p[i] == '\\') p[i] = '/';
    }
    return p;
}

std::string RepositoryStorage::joinPath(const std::string& a, const std::string& b) {
    if (a.empty()) return b;
    if (a.back() == '/') return a + b;
    return a + "/" + b;
}

std::string RepositoryStorage::parentPath(const std::string& path) {
    std::size_t pos = path.find_last_of("/\\");
    if (pos == std::string::npos) return "";
    return path.substr(0, pos);
}

std::string RepositoryStorage::fileName(const std::string& path) {
    std::size_t pos = path.find_last_of("/\\");
    if (pos == std::string::npos) return path;
    return path.substr(pos + 1);
}

void RepositoryStorage::writeCommitMetadata(const std::string& rootPath, const Commit& commit) {
    std::string dir = rootPath + "/.mygit/commits/" + commit.hash;
    ensureDirectory(dir);
    ensureDirectory(dir + "/files");

    std::ostringstream oss;
    oss << "hash=" << commit.hash << "\n";
    oss << "parent=" << commit.parentHash << "\n";
    oss << "authorName=" << commit.authorName << "\n";
    oss << "authorEmail=" << commit.authorEmail << "\n";
    oss << "timestamp=" << commit.timestamp << "\n";
    oss << "message=" << commit.message << "\n";
    oss << "files:\n";
    for (std::size_t i = 0; i < commit.files.size(); ++i) {
        const TrackedFile& tf = commit.files.get(i);
        oss << tf.path << "|" << tf.hash << "|" << tf.sourceCommitId << "\n";
    }
    writeFile(dir + "/meta.txt", oss.str());
}

void RepositoryStorage::saveCommit(const Repository& repo, const Commit& commit) {
    writeCommitMetadata(repo.workingDir, commit);
}

void RepositoryStorage::saveConfig(const Repository& repo) {
    std::ostringstream oss;
    oss << "name=" << repo.config.userName << "\n";
    oss << "email=" << repo.config.userEmail << "\n";
    oss << "remote=" << repo.config.remotePath << "\n";
    writeFile(repo.workingDir + "/.mygit/config", oss.str());
}

void RepositoryStorage::saveHead(const Repository& repo) {
    std::string content = repo.detached ? repo.headCommit : ("ref: " + repo.headRef);
    writeFile(repo.workingDir + "/.mygit/HEAD", content);
}

void RepositoryStorage::saveRefs(const Repository& repo) {
    MyArrayList<std::string> names = repo.refTable.getBranchNames();
    for (std::size_t i = 0; i < names.size(); ++i) {
        std::string branch = names.get(i);
        std::string commitId = repo.refTable.getRef(branch);
        writeFile(repo.workingDir + "/.mygit/refs/heads/" + branch, commitId);
    }
}

void RepositoryStorage::saveStaging(const Repository& repo) {
    std::ostringstream oss;
    MyArrayList<StagingEntry> entries = repo.stagingArea.inorder();
    for (std::size_t i = 0; i < entries.size(); ++i) {
        const StagingEntry& e = entries.get(i);
        oss << e.path << "|" << static_cast<int>(e.type) << "|" << e.hash << "\n";
    }
    writeFile(repo.workingDir + "/.mygit/staging/index.txt", oss.str());
}

void RepositoryStorage::saveMergeState(const Repository& repo) {
    if (!repo.mergeInProgress) {
        std::error_code ec;
        fs::remove(repo.workingDir + "/.mygit/MERGE_STATE", ec);
        return;
    }
    std::ostringstream oss;
    oss << "sourceBranch=" << repo.mergeState.sourceBranch << "\n";
    oss << "targetBranch=" << repo.mergeState.targetBranch << "\n";
    oss << "baseCommitId=" << repo.mergeState.baseCommitId << "\n";
    oss << "sourceHeadId=" << repo.mergeState.sourceHeadId << "\n";
    oss << "targetHeadId=" << repo.mergeState.targetHeadId << "\n";
    oss << "conflicts=";
    for (std::size_t i = 0; i < repo.mergeState.conflictFiles.size(); ++i) {
        if (i > 0) oss << ",";
        oss << repo.mergeState.conflictFiles.get(i);
    }
    oss << "\n";
    writeFile(repo.workingDir + "/.mygit/MERGE_STATE", oss.str());
}

void RepositoryStorage::saveBranchTree(const Repository& repo) {
    std::ostringstream oss;
    MyArrayList<std::string> allBranches = repo.branches.getAllBranchNames();
    for (std::size_t i = 0; i < allBranches.size(); ++i) {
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

Repository RepositoryStorage::load(const std::string& rootPath) {
    Repository repo(rootPath);

    std::string configPath = rootPath + "/.mygit/config";
    if (exists(configPath)) {
        std::string content = readFile(configPath);
        std::istringstream iss(content);
        std::string line;
        while (std::getline(iss, line)) {
            std::size_t pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            if (key == "name") repo.config.userName = val;
            else if (key == "email") repo.config.userEmail = val;
            else if (key == "remote") repo.config.remotePath = val;
        }
    }

    std::string headPath = rootPath + "/.mygit/HEAD";
    if (exists(headPath)) {
        std::string content = readFile(headPath);
        if (content.rfind("ref: ", 0) == 0) {
            repo.detached = false;
            repo.headRef = content.substr(5);
            std::string refPath = rootPath + "/.mygit/refs/heads/" + repo.headRef;
            if (exists(refPath)) repo.headCommit = readFile(refPath);
        } else {
            repo.detached = true;
            repo.headCommit = content;
        }
    }

    MyArrayList<std::string> commitDirs = listFiles(rootPath + "/.mygit/commits");
    for (std::size_t i = 0; i < commitDirs.size(); ++i) {
        std::string metaPath = commitDirs.get(i) + "/meta.txt";
        if (!exists(metaPath)) continue;
        Commit c;
        std::string content = readFile(metaPath);
        std::istringstream iss(content);
        std::string line;
        bool inFiles = false;
        while (std::getline(iss, line)) {
            if (line == "files:") { inFiles = true; continue; }
            if (inFiles) {
                std::size_t p1 = line.find('|');
                if (p1 == std::string::npos) continue;
                std::size_t p2 = line.find('|', p1 + 1);
                TrackedFile tf;
                tf.path = line.substr(0, p1);
                tf.hash = line.substr(p1 + 1, p2 - p1 - 1);
                tf.sourceCommitId = (p2 == std::string::npos) ? "" : line.substr(p2 + 1);
                c.files.add(tf);
                continue;
            }
            std::size_t pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            if (key == "hash") c.hash = val;
            else if (key == "parent") c.parentHash = val;
            else if (key == "authorName") c.authorName = val;
            else if (key == "authorEmail") c.authorEmail = val;
            else if (key == "timestamp") c.timestamp = std::stoll(val);
            else if (key == "message") c.message = val;
        }
        repo.commitIndex.insert(c);
    }

    repo.branches.initialize(repo.headRef.empty() ? "main" : repo.headRef);

    std::string treePath = rootPath + "/.mygit/refs/branch_tree.txt";
    if (exists(treePath)) {
        std::string content = readFile(treePath);
        std::istringstream iss(content);
        std::string line;
        MyArrayList<std::string> names;
        MyArrayList<std::string> parents;
        MyArrayList<std::string> forks;
        while (std::getline(iss, line)) {
            std::size_t p1 = line.find('|');
            if (p1 == std::string::npos) continue;
            std::size_t p2 = line.find('|', p1 + 1);
            names.add(line.substr(0, p1));
            parents.add(line.substr(p1 + 1, p2 - p1 - 1));
            forks.add((p2 == std::string::npos) ? "" : line.substr(p2 + 1));
        }
        for (std::size_t i = 0; i < names.size(); ++i) {
            if (names.get(i) == repo.headRef) continue;
            repo.branches.addBranch(names.get(i), parents.get(i), forks.get(i));
        }
    }

    MyArrayList<std::string> refs = listFiles(rootPath + "/.mygit/refs/heads");
    for (std::size_t i = 0; i < refs.size(); ++i) {
        std::string path = refs.get(i);
        std::string branch = fileName(path);
        if (!repo.branches.hasBranch(branch)) continue;
        std::string headId = readFile(path);
        repo.refTable.setRef(branch, headId);
        if (!headId.empty() && !repo.branches.getBranchHead(branch).empty() &&
            repo.branches.getBranchHead(branch) != headId) {
            repo.branches.addCommitToBranch(branch, headId);
        }
    }

    std::string indexPath = rootPath + "/.mygit/staging/index.txt";
    if (exists(indexPath)) {
        std::string content = readFile(indexPath);
        std::istringstream iss(content);
        std::string line;
        while (std::getline(iss, line)) {
            if (line.empty()) continue;
            std::size_t p1 = line.find('|');
            std::size_t p2 = line.find('|', p1 + 1);
            StagingEntry e;
            e.path = line.substr(0, p1);
            e.type = static_cast<ChangeType>(std::stoi(line.substr(p1 + 1, p2 - p1 - 1)));
            e.hash = line.substr(p2 + 1);
            repo.stagingArea.insert(e);
        }
    }

    std::string mergePath = rootPath + "/.mygit/MERGE_STATE";
    if (exists(mergePath)) {
        repo.mergeInProgress = true;
        std::string content = readFile(mergePath);
        std::istringstream iss(content);
        std::string line;
        while (std::getline(iss, line)) {
            std::size_t pos = line.find('=');
            if (pos == std::string::npos) continue;
            std::string key = line.substr(0, pos);
            std::string val = line.substr(pos + 1);
            if (key == "sourceBranch") repo.mergeState.sourceBranch = val;
            else if (key == "targetBranch") repo.mergeState.targetBranch = val;
            else if (key == "baseCommitId") repo.mergeState.baseCommitId = val;
            else if (key == "sourceHeadId") repo.mergeState.sourceHeadId = val;
            else if (key == "targetHeadId") repo.mergeState.targetHeadId = val;
            else if (key == "conflicts") {
                std::istringstream cs(val);
                std::string tok;
                while (std::getline(cs, tok, ',')) {
                    if (!tok.empty()) repo.mergeState.conflictFiles.add(tok);
                }
            }
        }
    }

    return repo;
}