#include "service/RepositoryService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"

bool RepositoryService::isInitialized(const std::string& workingDir) {
    return RepositoryStorage::exists(workingDir + "/.mygit");
}

Repository RepositoryService::init(const std::string& workingDir) {
    if (isInitialized(workingDir)) {
        throw RepositoryAlreadyExistsException();
    }
    RepositoryStorage::initDirectories(workingDir);
    Repository repo(workingDir);
    repo.headRef = "main";
    repo.branches.initialize("main");
    RepositoryStorage::writeFile(workingDir + "/.mygit/HEAD", "ref: main");
    RepositoryStorage::saveBranchTree(repo);
    return repo;
}

void RepositoryService::registerAuthor(Repository& repo, const std::string& name, const std::string& email) {
    if (email.find('@') == std::string::npos) {
        throw InvalidArgumentException("Invalid email address");
    }
    repo.config.userName = name;
    repo.config.userEmail = email;
    RepositoryStorage::saveConfig(repo);
}

Repository RepositoryService::loadOrThrow(const std::string& workingDir) {
    if (!isInitialized(workingDir)) {
        throw RepositoryNotInitializedException();
    }
    return RepositoryStorage::load(workingDir);
}