#include "clam/Support/UnifyFunctionExitNodes.hh"

#include "llvm/Transforms/Utils.h"

using namespace llvm;

namespace clam {

char UnifyFunctionExitNodesLegacyPass::ID = 0;

bool UnifyFunctionExitNodesLegacyPass::runOnFunction(Function &F) {
  return unifyFunctionExitNodes(F);
}

void UnifyFunctionExitNodesLegacyPass::getAnalysisUsage(
    AnalysisUsage &AU) const {
  AU.addPreservedID(BreakCriticalEdgesID);
  AU.addPreservedID(LowerSwitchID);
}

} // namespace clam

static llvm::RegisterPass<clam::UnifyFunctionExitNodesLegacyPass>
    X("clam-unify-function-exit-nodes",
      "Ensure each function has at most one return instruction");
