// Balance ops for agents: bot-match batches, arena duels, counter matrix, unit stats (balance_ops.fdg), trials of difficulty curves.
#pragma once
#include "Workspace.h"

namespace nemi::editor {
void registerBalanceOps(Workspace& ws);

// For FledgeOps.cpp: the types of the open rules, and the matches that an operation asks for.
Json balanceTypes(const Workspace& ws);
Json balanceArmorTypes(const Workspace& ws);
Json balanceFights(Workspace& ws, const Json& fights);
Json balanceMatches(Workspace& ws, const Json& asked);
Json balanceTrial(Workspace& ws, const Json& asked);   // two matches with the seats swapped
Json balanceAdvice(const Json& asked);                 // of the director of nemilib; null when it refuses the numbers
}
