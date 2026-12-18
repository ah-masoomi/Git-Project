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