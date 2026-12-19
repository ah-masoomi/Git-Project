#pragma once
#include <string>
#include <filesystem>
#include "datastructures/MyArrayList.hpp"
#include "core/Repository.hpp"

class RepositoryStorage {
public:
    static const std::string MYGIT_DIR;
    static const std::string HEAD_FILE;
    static const std::string CONFIG_FILE;
    static const std::string MERGE_STATE_FILE;
    static const std::string STAGING_DIR;
    static const std::string REFS_DIR;
    static const std::string HEADS_DIR;
    static const std::string COMMITS_DIR;
    static const std::string PULL_REQUESTS_DIR;

    static void initDirectories(const std::string& rootPath);
    static bool exists(const std::string& path);
    static std::string readFile(const std::string& path);
    static void writeFile(const std::string& path, const std::string& content);
    static void appendFile(const std::string& path, const std::string& content);
    static void deleteFile(const std::string& path);
    static void copyFile(const std::string& src, const std::string& dst);
    static void ensureDirectory(const std::string& path);
    static void removeDirectoryRecursive(const std::string& path);
    static MyArrayList<std::string> listFiles(const std::string& dirPath);
    static MyArrayList<std::string> walkFiles(const std::string& dirPath);
    static std::string normalizePath(const std::string& path);
    static std::string joinPath(const std::string& a, const std::string& b);
    static std::string parentPath(const std::string& path);
    static std::string fileName(const std::string& path);

    static Repository load(const std::string& rootPath);
    static void save(const Repository& repo);
    static void saveConfig(const Repository& repo);
    static void saveHead(const Repository& repo);
    static void saveRefs(const Repository& repo);
    static void saveStaging(const Repository& repo);
    static void saveMergeState(const Repository& repo);
    static void saveBranchTree(const Repository& repo);
    static void saveCommit(const Repository& repo, const Commit& commit);
    static void writeCommitMetadata(const std::string& rootPath, const Commit& commit);
};