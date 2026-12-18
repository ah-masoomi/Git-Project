#include "core/Conflict.hpp"

MergeState::MergeState()
    : sourceBranch(""), targetBranch(""), baseCommitId(""),
      sourceHeadId(""), targetHeadId("") {}