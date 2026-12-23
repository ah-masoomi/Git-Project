#include "view/ConsoleView.hpp"
#include "service/RepositoryService.hpp"
#include "service/WorkspaceService.hpp"
#include "service/CommitService.hpp"
#include "service/HistoryService.hpp"
#include "service/BranchService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include <iostream>
#include <sstream>

MyArrayList<std::string> ConsoleView::tokenize(const std::string& line) {
    MyArrayList<std::string> tokens;
    std::string current;
    bool inQuotes = false;
    for (std::size_t i = 0; i < line.size(); ++i) {
        char c = line[i];
        if (c == '"') { inQuotes = !inQuotes; continue; }
        if (c == ' ' && !inQuotes) {
            if (!current.empty()) { tokens.add(current); current.clear(); }
        } else {
            current.push_back(c);
        }
    }
    if (!current.empty()) tokens.add(current);
    return tokens;
}

void ConsoleView::printHelp() {
    std::cout << "Commands:\n";
    std::cout << "  git init\n";
    std::cout << "  git register <name> <email>\n";
    std::cout << "  git add <path|.>\n";
    std::cout << "  git rm <file>\n";
    std::cout << "  git ls-files\n";
    std::cout << "  git status\n";
    std::cout << "  git commit -m \"<message>\"\n";
    std::cout << "  git restore [--staged] <file>\n";
    std::cout << "  git log\n";
    std::cout << "  git show <commit_id>\n";
    std::cout << "  git search \"<keyword>\"\n";
    std::cout << "  git branch [<name>]\n";
    std::cout << "  git checkout <branch|commit_id>\n";
    std::cout << "  help\n";
    std::cout << "  exit\n";
}

void ConsoleView::handleCommand(const MyArrayList<std::string>& tokens, bool& repoReady, Repository& repo, const std::string& workingDir) {
    if (tokens.isEmpty()) return;
    std::string cmd = tokens.get(0);
    if (cmd == "help") { printHelp(); return; }
    if (cmd != "git") {
        std::cout << "Unknown command\n";
        return;
    }
    if (tokens.size() < 2) {
        std::cout << "Usage: git <subcommand>\n";
        return;
    }

    std::string sub = tokens.get(1);

    if (sub == "init") {
        Repository newRepo = RepositoryService::init(workingDir);
        repo = newRepo;
        repoReady = true;
        std::cout << "Initialized empty repository\n";
        return;
    }

    if (!repoReady) throw RepositoryNotInitializedException();

    if (sub == "register") {
        if (tokens.size() < 4) { std::cout << "Usage: git register <name> <email>\n"; return; }
        RepositoryService::registerAuthor(repo, tokens.get(2), tokens.get(3));
        std::cout << "Author set\n";
        return;
    }
    if (sub == "add") {
        if (tokens.size() < 3) { std::cout << "Usage: git add <path|.>\n"; return; }
        WorkspaceService::addPath(repo, tokens.get(2));
        return;
    }
    if (sub == "rm") {
        if (tokens.size() < 3) { std::cout << "Usage: git rm <file>\n"; return; }
        WorkspaceService::removeFile(repo, tokens.get(2));
        return;
    }
    if (sub == "ls-files") {
        MyArrayList<std::string> files = WorkspaceService::lsFiles(repo);
        for (std::size_t i = 0; i < files.size(); ++i) std::cout << files.get(i) << "\n";
        return;
    }
    if (sub == "status") { WorkspaceService::printStatus(repo); return; }
    if (sub == "commit") {
        if (tokens.size() < 4 || tokens.get(2) != "-m") {
            std::cout << "Usage: git commit -m \"<message>\"\n";
            return;
        }
        Commit c = CommitService::createCommit(repo, tokens.get(3));
        std::cout << "[" << repo.headRef << " " << c.hash.substr(0, 7) << "] " << c.message << "\n";
        return;
    }
    if (sub == "restore") {
        if (tokens.size() < 3) { std::cout << "Usage: git restore [--staged] <file>\n"; return; }
        if (tokens.get(2) == "--staged" && tokens.size() >= 4) {
            WorkspaceService::restore(repo, tokens.get(3), true);
        } else {
            WorkspaceService::restore(repo, tokens.get(2), false);
        }
        return;
    }
    if (sub == "log") { HistoryService::log(repo); return; }
    if (sub == "show") {
        if (tokens.size() < 3) { std::cout << "Usage: git show <commit_id>\n"; return; }
        HistoryService::show(repo, tokens.get(2));
        return;
    }
    if (sub == "search") {
        if (tokens.size() < 3) { std::cout << "Usage: git search \"<keyword>\"\n"; return; }
        HistoryService::search(repo, tokens.get(2));
        return;
    }
    if (sub == "branch") {
        if (tokens.size() == 2) { BranchService::listBranches(repo); return; }
        BranchService::createBranch(repo, tokens.get(2));
        return;
    }
    if (sub == "checkout") {
        if (tokens.size() < 3) { std::cout << "Usage: git checkout <branch|commit_id>\n"; return; }
        BranchService::checkout(repo, tokens.get(2));
        return;
    }
    std::cout << "Unknown git subcommand: " << sub << "\n";
}

void ConsoleView::run(const std::string& workingDir) {
    Repository repo(workingDir);
    bool repoReady = RepositoryService::isInitialized(workingDir);
    if (repoReady) repo = RepositoryService::loadOrThrow(workingDir);
    std::string line;
    while (true) {
        std::cout << "> ";
        if (!std::getline(std::cin, line)) break;
        if (line == "exit") break;
        MyArrayList<std::string> tokens = tokenize(line);
        try {
            handleCommand(tokens, repoReady, repo, workingDir);
        } catch (const VcsException& e) {
            std::cout << "Error: " << e.getMessage() << "\n";
        } catch (const std::exception& e) {
            std::cout << "Error: " << e.what() << "\n";
        }
    }
}