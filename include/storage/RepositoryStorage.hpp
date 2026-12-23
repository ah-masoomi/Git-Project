#pragma once
#include <string>
#include <filesystem>
#include <iostream>
#include "datastructures/MyArrayList.hpp"
#include "core/Repository.hpp"

using namespace std;

class RepositoryStorage {
public:
    static const string MYGIT_DIR;
    static const string HEAD_FILE;
    static const string CONFIG_FILE;
    static const string MERGE_STATE_FILE;
    static const string STAGING_DIR;
    static const string REFS_DIR;
    static const string HEADS_DIR;
    static const string COMMITS_DIR;
    static const string PULL_REQUESTS_DIR;

    static void initDirectories(const string& rootPath);
    static bool exists(const string& path);
    static string readFile(const string& path);
    static void writeFile(const string& path, const string& content);
    static void appendFile(const string& path, const string& content);
    static void deleteFile(const string& path);
    static void copyFile(const string& src, const string& dst);
    static void ensureDirectory(const string& path);
    static void removeDirectoryRecursive(const string& path);
    static MyArrayList<string> listFiles(const string& dirPath);
    static MyArrayList<string> walkFiles(const string& dirPath);
    static string normalizePath(const string& path);
    static string joinPath(const string& a, const string& b);
    static string parentPath(const string& path);
    static string fileName(const string& path);

    static Repository load(const string& rootPath);
    static void save(const Repository& repo);
    static void saveConfig(const Repository& repo);
    static void saveHead(const Repository& repo);
    static void saveRefs(const Repository& repo);
    static void saveStaging(const Repository& repo);
    static void saveMergeState(const Repository& repo);
    static void saveBranchTree(const Repository& repo);
    static void saveCommit(const Repository& repo, const Commit& commit);
    static void writeCommitMetadata(const string& rootPath, const Commit& commit);
};