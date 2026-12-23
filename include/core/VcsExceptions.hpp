#pragma once
#include <string>
#include <iostream>
#include "core/VcsException.hpp"

using namespace std;

class RepositoryNotInitializedException : public VcsException {
public:
    explicit RepositoryNotInitializedException(const string& msg = "Repository not initialized")
        : VcsException(msg) {}
    string getName() const override { return "RepositoryNotInitializedException"; }
};

class RepositoryAlreadyExistsException : public VcsException {
public:
    explicit RepositoryAlreadyExistsException(const string& msg = "Repository already exists")
        : VcsException(msg) {}
    string getName() const override { return "RepositoryAlreadyExistsException"; }
};

class AlreadyInitializedException : public VcsException {
public:
    explicit AlreadyInitializedException(const string& msg = "Already initialized")
        : VcsException(msg) {}
    string getName() const override { return "AlreadyInitializedException"; }
};

class AuthorNotRegisteredException : public VcsException {
public:
    explicit AuthorNotRegisteredException(const string& msg = "Author not registered")
        : VcsException(msg) {}
    string getName() const override { return "AuthorNotRegisteredException"; }
};

class NoCommitsException : public VcsException {
public:
    explicit NoCommitsException(const string& msg = "No commits yet")
        : VcsException(msg) {}
    string getName() const override { return "NoCommitsException"; }
};

class PathNotFoundException : public VcsException {
public:
    explicit PathNotFoundException(const string& msg = "Path not found")
        : VcsException(msg) {}
    string getName() const override { return "PathNotFoundException"; }
};

class StagingEmptyException : public VcsException {
public:
    explicit StagingEmptyException(const string& msg = "Nothing to commit")
        : VcsException(msg) {}
    string getName() const override { return "StagingEmptyException"; }
};

class DetachedHeadException : public VcsException {
public:
    explicit DetachedHeadException(const string& msg = "Operation not allowed in detached HEAD")
        : VcsException(msg) {}
    string getName() const override { return "DetachedHeadException"; }
};

class InvalidBranchNameException : public VcsException {
public:
    explicit InvalidBranchNameException(const string& msg = "Invalid branch name")
        : VcsException(msg) {}
    string getName() const override { return "InvalidBranchNameException"; }
};

class BranchNotFoundException : public VcsException {
public:
    explicit BranchNotFoundException(const string& msg = "Branch not found")
        : VcsException(msg) {}
    string getName() const override { return "BranchNotFoundException"; }
};

class BranchAlreadyExistsException : public VcsException {
public:
    explicit BranchAlreadyExistsException(const string& msg = "Branch already exists")
        : VcsException(msg) {}
    string getName() const override { return "BranchAlreadyExistsException"; }
};

class CommitNotFoundException : public VcsException {
public:
    explicit CommitNotFoundException(const string& msg = "Commit not found")
        : VcsException(msg) {}
    string getName() const override { return "CommitNotFoundException"; }
};

class WorkingTreeNotCleanException : public VcsException {
public:
    explicit WorkingTreeNotCleanException(const string& msg = "Working tree not clean")
        : VcsException(msg) {}
    string getName() const override { return "WorkingTreeNotCleanException"; }
};

class MergeInProgressException : public VcsException {
public:
    explicit MergeInProgressException(const string& msg = "Merge in progress")
        : VcsException(msg) {}
    string getName() const override { return "MergeInProgressException"; }
};

class NoMergeInProgressException : public VcsException {
public:
    explicit NoMergeInProgressException(const string& msg = "No merge in progress")
        : VcsException(msg) {}
    string getName() const override { return "NoMergeInProgressException"; }
};

class ConflictNotResolvableException : public VcsException {
public:
    explicit ConflictNotResolvableException(const string& msg = "Conflict not resolvable")
        : VcsException(msg) {}
    string getName() const override { return "ConflictNotResolvableException"; }
};

class RemoteNotConfiguredException : public VcsException {
public:
    explicit RemoteNotConfiguredException(const string& msg = "Remote not configured")
        : VcsException(msg) {}
    string getName() const override { return "RemoteNotConfiguredException"; }
};

class InvalidRemotePathException : public VcsException {
public:
    explicit InvalidRemotePathException(const string& msg = "Invalid remote path")
        : VcsException(msg) {}
    string getName() const override { return "InvalidRemotePathException"; }
};

class PushRejectedException : public VcsException {
public:
    explicit PushRejectedException(const string& msg = "Push rejected")
        : VcsException(msg) {}
    string getName() const override { return "PushRejectedException"; }
};

class PullRejectedException : public VcsException {
public:
    explicit PullRejectedException(const string& msg = "Pull rejected")
        : VcsException(msg) {}
    string getName() const override { return "PullRejectedException"; }
};

class FileIOException : public VcsException {
public:
    explicit FileIOException(const string& msg = "File I/O error")
        : VcsException(msg) {}
    string getName() const override { return "FileIOException"; }
};

class InvalidArgumentException : public VcsException {
public:
    explicit InvalidArgumentException(const string& msg = "Invalid argument")
        : VcsException(msg) {}
    string getName() const override { return "InvalidArgumentException"; }
};  