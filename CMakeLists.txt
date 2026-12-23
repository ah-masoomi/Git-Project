cmake_minimum_required(VERSION 3.20)
project(mygit)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

file(GLOB_RECURSE SOURCES "src/*.cpp")

add_executable(mygit-cli ${SOURCES}
        src/core/Commit.cpp
        include/core/StagingEntry.hpp
        src/core/StagingEntry.cpp
        include/core/Branch.hpp
        src/core/Branch.cpp
        include/core/Conflict.hpp
        src/core/Conflict.cpp
        include/algorithms/Hasher.hpp
        src/algorithms/Hasher.cpp
        include/storage/RepositoryStorage.hpp
        src/storage/RepositoryStorage.cpp
        include/core/RefTable.hpp
        src/core/RefTable.cpp
        src/core/Config.cpp
        include/core/Config.hpp
        include/core/Repository.hpp
        src/core/Repository.cpp
        include/datastructures/BST.hpp
        include/datastructures/BST.tpp
        include/datastructures/AVLTree.hpp
        include/datastructures/AVLTree.tpp
        include/datastructures/MyPriorityQueue.hpp
        include/datastructures/MyPriorityQueue.tpp
        include/datastructures/BranchTree.hpp
        src/datastructures/BranchTree.cpp
        include/algorithms/LcaFinder.hpp
        src/algorithms/LcaFinder.cpp
        include/service/RepositoryService.hpp
        src/service/RepositoryService.cpp
        include/service/WorkspaceService.hpp
        src/service/WorkspaceService.cpp
        include/service/CommitService.hpp
        src/service/CommitService.cpp
        include/view/ConsoleView.hpp
        src/view/ConsoleView.cpp
        include/service/HistoryService.hpp
        src/service/HistoryService.cpp
        include/service/BranchService.hpp
        src/service/BranchService.cpp
        include/service/MergeService.hpp
        src/service/MergeService.cpp
        include/service/RemoteService.hpp
        src/service/RemoteService.cpp
)