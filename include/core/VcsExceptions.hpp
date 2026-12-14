#pragma once
#include "core/VcsException.hpp"

class RepositoryNotInitializedException : public VcsException {
public:
    explicit RepositoryNotInitializedException(const std::string& msg = "Repository not initialized")
        : VcsException(msg) {}
    std::string getName() const override { return "RepositoryNotInitializedException"; }
};

class RepositoryAlreadyExistsException : public VcsException {
public:
    explicit RepositoryAlreadyExistsException(const std::string& msg = "Repository already exists")
        : VcsException(msg) {}
    std::string getName() const override { return "RepositoryAlreadyExistsException"; }
};

class AuthorNotRegisteredException : public VcsException {
public:
    explicit AuthorNotRegisteredException(const std::string& msg = "Author not registered")
        : VcsException(msg) {}
    std::string getName() const override { return "AuthorNotRegisteredException"; }
};

class NoCommitsException : public VcsException {
public:
    explicit NoCommitsException(const std::string& msg = "No commits yet")
        : VcsException(msg) {}
    std::string getName() const override { return "NoCommitsException"; }
};

class PathNotFoundException : public VcsException {
public:
    explicit PathNotFoundException(const std::string& msg = "Path not found")
        : VcsException(msg) {}
    std::string getName() const override { return "PathNotFoundException"; }
};

class StagingEmptyException : public VcsException {
public:
    explicit StagingEmptyException(const std::string& msg = "Nothing to commit")
        : VcsException(msg) {}
    std::string getName() const override { return "StagingEmptyException"; }
};

class DetachedHeadException : public VcsException {
public:
    explicit DetachedHeadException(const std::string& msg = "Operation not allowed in detached HEAD")
        : VcsException(msg) {}
    std::string getName() const override { return "DetachedHeadException"; }
};

class InvalidBranchNameException : public VcsException {
public:
    explicit InvalidBranchNameException(const std::string& msg = "Invalid branch name")
        : VcsException(msg) {}
    std::string getName() const override { return "InvalidBranchNameException"; }
};

class BranchNotFoundException : public VcsException {
public:
    explicit BranchNotFoundException(const std::string& msg = "Branch not found")
        : VcsException(msg) {}
    std::string getName() const override { return "BranchNotFoundException"; }
};

class BranchAlreadyExistsException : public VcsException {
public:
    explicit BranchAlreadyExistsException(const std::string& msg = "Branch already exists")
        : VcsException(msg) {}
    std::string getName() const override { return "BranchAlreadyExistsException"; }
};

class CommitNotFoundException : public VcsException {
public:
    explicit CommitNotFoundException(const std::string& msg = "Commit not found")
        : VcsException(msg) {}
    std::string getName() const override { return "CommitNotFoundException"; }
};

class WorkingTreeNotCleanException : public VcsException {
public:
    explicit WorkingTreeNotCleanException(const std::string& msg = "Working tree not clean")
        : VcsException(msg) {}
    std::string getName() const override { return "WorkingTreeNotCleanException"; }
};

class MergeInProgressException : public VcsException {
public:
    explicit MergeInProgressException(const std::string& msg = "Merge in progress")
        : VcsException(msg) {}
    std::string getName() const override { return "MergeInProgressException"; }
};

class NoMergeInProgressException : public VcsException {
public:
    explicit NoMergeInProgressException(const std::string& msg = "No merge in progress")
        : VcsException(msg) {}
    std::string getName() const override { return "NoMergeInProgressException"; }
};

class ConflictNotResolvableException : public VcsException {
public:
    explicit ConflictNotResolvableException(const std::string& msg = "Conflict not resolvable")
        : VcsException(msg) {}
    std::string getName() const override { return "ConflictNotResolvableException"; }
};

class RemoteNotConfiguredException : public VcsException {
public:
    explicit RemoteNotConfiguredException(const std::string& msg = "Remote not configured")
        : VcsException(msg) {}
    std::string getName() const override { return "RemoteNotConfiguredException"; }
};

class PushRejectedException : public VcsException {
public:
    explicit PushRejectedException(const std::string& msg = "Push rejected")
        : VcsException(msg) {}
    std::string getName() const override { return "PushRejectedException"; }
};

class PullRejectedException : public VcsException {
public:
    explicit PullRejectedException(const std::string& msg = "Pull rejected")
        : VcsException(msg) {}
    std::string getName() const override { return "PullRejectedException"; }
};

class FileIOException : public VcsException {
public:
    explicit FileIOException(const std::string& msg = "File I/O error")
        : VcsException(msg) {}
    std::string getName() const override { return "FileIOException"; }
};

class InvalidArgumentException : public VcsException {
public:
    explicit InvalidArgumentException(const std::string& msg = "Invalid argument")
        : VcsException(msg) {}
    std::string getName() const override { return "InvalidArgumentException"; }
};