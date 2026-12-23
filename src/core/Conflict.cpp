#include "core/Conflict.hpp"

using namespace std;

MergeState::MergeState()
    : sourceBranch(""), targetBranch(""), baseCommitId(""),
      sourceHeadId(""), targetHeadId("") {}