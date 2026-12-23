#include "view/ConsoleView.hpp"
#include "service/RepositoryService.hpp"
#include "service/WorkspaceService.hpp"
#include "service/CommitService.hpp"
#include "service/HistoryService.hpp"
#include "service/BranchService.hpp"
#include "service/MergeService.hpp"
#include "service/RemoteService.hpp"
#include "storage/RepositoryStorage.hpp"
#include "core/VcsExceptions.hpp"
#include <iostream>
#include <sstream>

using namespace std;

MyArrayList<string> ConsoleView::tokenize(const string& line) {
    MyArrayList<string> tokens;
    string current;
    bool inQuotes = false;
    for (size_t i = 0; i < line.size(); ++i) {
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
    cout << "Commands:\n";
    cout << "  git init\n";
    cout << "  git register <name> <email>\n";
    cout << "  git add <path|.>\n";
    cout << "  git rm <file>\n";
    cout << "  git ls-files\n";
    cout << "  git status\n";
    cout << "  git commit -m \"<message>\"\n";
    cout << "  git restore [--staged] <file>\n";
    cout << "  git log\n";
    cout << "  git show <commit_id>\n";
    cout << "  git search \"<keyword>\"\n";
    cout << "  git branch [<name>]\n";
    cout << "  git checkout <branch|commit_id>\n";
    cout << "  git merge <source_branch>\n";
    cout << "  git merge --abort\n";
    cout << "  git conflict resolve <file> --use <ours|theirs|manual>\n";
    cout << "  git revert <commit_id>\n";
    cout << "  git remote <remote_path>\n";
    cout << "  git clone <remote_path> <local_path>\n";
    cout << "  git push <branch>\n";
    cout << "  git pull <branch>\n";
    cout << "  git pull-request ...\n";
    cout << "  help\n";
    cout << "  exit\n";
}

void ConsoleView::handleCommand(const MyArrayList<string>& tokens, bool& repoReady, Repository& repo, const string& workingDir) {
    if (tokens.isEmpty()) return;
    string cmd = tokens.get(0);
    if (cmd == "help") { printHelp(); return; }
    if (cmd != "git") { cout << "Unknown command\n"; return; }
    if (tokens.size() < 2) { cout << "Usage: git <subcommand>\n"; return; }

    string sub = tokens.get(1);

    if (sub == "init") {
        Repository newRepo = RepositoryService::init(workingDir);
        repo = newRepo;
        repoReady = true;
        cout << "Initialized empty repository\n";
        return;
    }
    if (sub == "clone") {
        if (tokens.size() < 4) { cout << "Usage: git clone <remote_path> <local_path>\n"; return; }
        RemoteService::cloneRepo(tokens.get(2), tokens.get(3));
        repo = RepositoryService::loadOrThrow(workingDir);
        repoReady = true;
        return;
    }
    if (!repoReady) throw RepositoryNotInitializedException();

    if (sub == "register") {
        if (tokens.size() < 4) { cout << "Usage: git register <name> <email>\n"; return; }
        RepositoryService::registerAuthor(repo, tokens.get(2), tokens.get(3));
        cout << "Author set\n";
        return;
    }
    if (sub == "add") {
        if (tokens.size() < 3) { cout << "Usage: git add <path|.>\n"; return; }
        WorkspaceService::addPath(repo, tokens.get(2));
        return;
    }
    if (sub == "rm") {
        if (tokens.size() < 3) { cout << "Usage: git rm <file>\n"; return; }
        WorkspaceService::removeFile(repo, tokens.get(2));
        return;
    }
    if (sub == "ls-files") {
        MyArrayList<string> files = WorkspaceService::lsFiles(repo);
        for (size_t i = 0; i < files.size(); ++i) cout << files.get(i) << "\n";
        return;
    }
    if (sub == "status") { WorkspaceService::printStatus(repo); return; }
    if (sub == "commit") {
        if (tokens.size() < 4 || tokens.get(2) != "-m") { cout << "Usage: git commit -m \"<message>\"\n"; return; }
        Commit c = CommitService::createCommit(repo, tokens.get(3));
        cout << "[" << repo.headRef << " " << c.hash.substr(0, 7) << "] " << c.message << "\n";
        return;
    }
    if (sub == "restore") {
        if (tokens.size() < 3) { cout << "Usage: git restore [--staged] <file>\n"; return; }
        if (tokens.get(2) == "--staged" && tokens.size() >= 4) WorkspaceService::restore(repo, tokens.get(3), true);
        else WorkspaceService::restore(repo, tokens.get(2), false);
        return;
    }
    if (sub == "log") { HistoryService::log(repo); return; }
    if (sub == "show") {
        if (tokens.size() < 3) { cout << "Usage: git show <commit_id>\n"; return; }
        HistoryService::show(repo, tokens.get(2));
        return;
    }
    if (sub == "search") {
        if (tokens.size() < 3) { cout << "Usage: git search \"<keyword>\"\n"; return; }
        HistoryService::search(repo, tokens.get(2));
        return;
    }
    if (sub == "branch") {
        if (tokens.size() == 2) { BranchService::listBranches(repo); return; }
        BranchService::createBranch(repo, tokens.get(2));
        return;
    }
    if (sub == "checkout") {
        if (tokens.size() < 3) { cout << "Usage: git checkout <branch|commit_id>\n"; return; }
        BranchService::checkout(repo, tokens.get(2));
        return;
    }
    if (sub == "merge") {
        if (tokens.size() >= 3 && tokens.get(2) == "--abort") { MergeService::mergeAbort(repo); return; }
        if (tokens.size() < 3) { cout << "Usage: git merge <source_branch>\n"; return; }
        MergeService::merge(repo, tokens.get(2));
        return;
    }
    if (sub == "conflict") {
        if (tokens.size() < 6 || tokens.get(2) != "resolve" || tokens.get(4) != "--use") {
            cout << "Usage: git conflict resolve <file> --use <ours|theirs|manual>\n";
            return;
        }
        MergeService::conflictResolve(repo, tokens.get(3), tokens.get(5));
        return;
    }
    if (sub == "revert") {
        if (tokens.size() < 3) { cout << "Usage: git revert <commit_id>\n"; return; }
        MergeService::revert(repo, tokens.get(2));
        return;
    }
    if (sub == "remote") {
        if (tokens.size() < 3) { cout << "Usage: git remote <remote_path>\n"; return; }
        RemoteService::setRemote(repo, tokens.get(2));
        cout << "Remote set\n";
        return;
    }
    if (sub == "push") {
        if (tokens.size() < 3) { cout << "Usage: git push <branch>\n"; return; }
        RemoteService::push(repo, tokens.get(2));
        return;
    }
    if (sub == "pull") {
        if (tokens.size() < 3) { cout << "Usage: git pull <branch>\n"; return; }
        RemoteService::pull(repo, tokens.get(2));
        return;
    }
    if (sub == "pull-request") {
        MyArrayList<string> prArgs;
        for (size_t i = 1; i < tokens.size(); ++i) prArgs.add(tokens.get(i));
        RemoteService::pullRequest(repo, prArgs);
        return;
    }
    cout << "Unknown git subcommand: " << sub << "\n";
}

void ConsoleView::run(const string& workingDir) {
    Repository repo(workingDir);
    bool repoReady = RepositoryService::isInitialized(workingDir);
    if (repoReady) repo = RepositoryService::loadOrThrow(workingDir);
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line == "exit") break;
        MyArrayList<string> tokens = tokenize(line);
        try {
            handleCommand(tokens, repoReady, repo, workingDir);
        } catch (const VcsException& e) {
            cout << "Error: " << e.getMessage() << "\n";
        } catch (const std::exception& e) {
            cout << "Error: " << e.what() << "\n";
        }
    }
}