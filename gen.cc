/*
 * Copyright (c) 2026 Ryan Moeller
 * SPDX-License-Identifier: BSD-2-Clause
 */

#include <clang/Frontend/CompilerInstance.h>
#include <clang/Frontend/FrontendActions.h>
#include <clang/Lex/PPCallbacks.h>
#include <clang/Tooling/Tooling.h>

#include <memory>

using namespace clang;
using namespace clang::tooling;

class SysctlCallbacks : public PPCallbacks {
public:
	explicit SysctlCallbacks(SourceManager &source_manager)
		: source_manager_(source_manager), first_(true)
	{
		llvm::outs() << R"(
/* this file is generated */
#include <sys/sysctl.h>
#include <stdio.h>

int main(void) {
	puts("// this file is generated");
)";
	}

	void MacroDefined(
		const Token &macro_name,
		const MacroDirective *directive
	) override {
		const auto *identifier = macro_name.getIdentifierInfo();
		if (identifier == nullptr)
			return;

		const auto location = source_manager_.getSpellingLoc(
			directive->getLocation()
		);
		auto loc = source_manager_.getPresumedLoc(location);
		if (loc.isInvalid())
			return;
		const StringRef file = loc.getFilename();
		if (!file.ends_with("/sys/sysctl.h"))
			return;

		const StringRef name = identifier->getName();
		if (name.starts_with('_'))
			return;
		llvm::outs() << "printf(\""
			     << (first_ ? (first_ = false, "") : "\\n")
			     << "pub const " << name.lower() << " = %#x\\n\", "
			     << name.str() << ");\n";
	}

	~SysctlCallbacks() override {
		llvm::outs() << R"(
	return 0;
}
)";
	}

private:
	SourceManager &source_manager_;
	bool first_;
};

class SysctlAction : public PreprocessOnlyAction {
protected:
	void ExecuteAction() override {
		auto &preprocessor = getCompilerInstance().getPreprocessor();
		auto &source_manager = getCompilerInstance().getSourceManager();

		preprocessor.addPPCallbacks(
			std::make_unique<SysctlCallbacks>(source_manager)
		);

		PreprocessOnlyAction::ExecuteAction();
	}
};

int
main(void)
{
	const bool success = runToolOnCodeWithArgs(
		std::make_unique<SysctlAction>(),
		R"(
#define _SYS_CDEFS_H_
#define _SYS__TYPES_H_
#include <sys/sysctl.h>
)",
		{"-x", "c"},
		"sysctl-gen.c"
	);
	return (success ? 0 : 1);
}
