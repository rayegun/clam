#pragma once

/**
 * UnifyFunctionExitNodes pass for both new and legacy pass managers.
 *
 * CfgBuilder requires each function to have at most one return instruction
 * (it reports CLAM_ERROR otherwise). LLVM 18 removed the legacy wrapper and
 * LLVM 23 removed UnifyFunctionExitNodesPass completely, so Clam now provides
 * both the new-PM pass and its legacy FunctionPass wrapper directly.
 **/

#include "llvm/IR/BasicBlock.h"
#include "llvm/IR/Function.h"
#include "llvm/IR/Instructions.h"
#include "llvm/IR/PassManager.h"
#include "llvm/IR/Type.h"
#include "llvm/Pass.h"

#include <vector>

namespace clam {

inline bool unifyFunctionExitNodes(llvm::Function &F) {
  using namespace llvm;
  bool Changed = false;

  std::vector<BasicBlock *> UnreachableBlocks;
  std::vector<BasicBlock *> ReturningBlocks;
  for (BasicBlock &BB : F) {
    if (isa<UnreachableInst>(BB.getTerminator()))
      UnreachableBlocks.push_back(&BB);
    else if (isa<ReturnInst>(BB.getTerminator()))
      ReturningBlocks.push_back(&BB);
  }

  if (UnreachableBlocks.size() > 1) {
    BasicBlock *UnreachableBlock =
        BasicBlock::Create(F.getContext(), "UnifiedUnreachableBlock", &F);
    new UnreachableInst(F.getContext(), UnreachableBlock);
    for (BasicBlock *BB : UnreachableBlocks) {
      BB->back().eraseFromParent();
      UncondBrInst::Create(UnreachableBlock, BB);
    }
    Changed = true;
  }

  if (ReturningBlocks.size() > 1) {
    BasicBlock *NewRetBlock =
        BasicBlock::Create(F.getContext(), "UnifiedReturnBlock", &F);
    PHINode *PN = nullptr;
    if (F.getReturnType()->isVoidTy()) {
      ReturnInst::Create(F.getContext(), nullptr, NewRetBlock);
    } else {
      PN = PHINode::Create(F.getReturnType(), ReturningBlocks.size(),
                           "UnifiedRetVal");
      PN->insertInto(NewRetBlock, NewRetBlock->end());
      ReturnInst::Create(F.getContext(), PN, NewRetBlock);
    }
    for (BasicBlock *BB : ReturningBlocks) {
      if (PN)
        PN->addIncoming(BB->getTerminator()->getOperand(0), BB);
      BB->back().eraseFromParent();
      UncondBrInst::Create(NewRetBlock, BB);
    }
    Changed = true;
  }

  return Changed;
}

class UnifyFunctionExitNodesPass
    : public llvm::PassInfoMixin<UnifyFunctionExitNodesPass> {
public:
  llvm::PreservedAnalyses run(llvm::Function &F,
                              llvm::FunctionAnalysisManager &) {
    return unifyFunctionExitNodes(F) ? llvm::PreservedAnalyses::none()
                                     : llvm::PreservedAnalyses::all();
  }
};

class UnifyFunctionExitNodesLegacyPass : public llvm::FunctionPass {
public:
  static char ID;

  UnifyFunctionExitNodesLegacyPass() : llvm::FunctionPass(ID) {}

  virtual bool runOnFunction(llvm::Function &F) override;

  virtual void getAnalysisUsage(llvm::AnalysisUsage &AU) const override;

  virtual llvm::StringRef getPassName() const override {
    return "Clam: Unify function exit nodes";
  }
};
} // namespace clam
