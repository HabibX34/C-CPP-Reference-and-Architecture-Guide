//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.07] ShellIntegrationTests — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Create the fixture profile and target directory first. Reinstall is idempotent for
/// the same data and removal restores the original lines.
/// Expected result: Create the fixture profile and target directory first. Reinstall is
/// idempotent for the same data and removal restores the original lines.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/posix_rc/install.sh
/// Platform: Linux Bash and macOS Zsh or Bash
/// Build target: guide_3_05_07

/// This C++ view emits the exact native companion. Run the .ps1 or .sh file with the documented
/// arguments when studying the shell operations themselves.
#include <iostream>
#include <string_view>

int main() {
    /// A raw string preserves shell quotes, dollar signs and newlines verbatim.
    constexpr std::string_view script = R"GUIDE_NATIVE(#!/usr/bin/env bash
set -euo pipefail
fixture=$1
installer="$(cd "$(dirname "$0")" && pwd)/install.sh"
ShellIntegrationTests() {
mkdir -p "$fixture"
scratch="$(mktemp -d "$fixture/run.XXXXXXXX")"
trap 'rm -rf "$scratch"' EXIT
directory="$scratch/project's files"
mkdir "$directory"
rc="$scratch/.bashrc"
printf '%s\n' '# preexisting startup line' > "$rc"
cp "$rc" "$scratch/before"
sh "$installer" preview bash "$rc" "$directory" > "$scratch/preview"
cmp "$rc" "$scratch/before"
sh "$installer" install bash "$rc" "$directory"
cp "$rc" "$scratch/installed"
sh "$installer" install bash "$rc" "$directory"
cmp "$rc" "$scratch/installed"
actual="$(bash --noprofile --rcfile "$rc" -ic 'goto_proj && pwd' 2>/dev/null)"
test "$actual" = "$directory"
sh "$installer" remove bash "$rc" "$directory"
cmp "$rc" "$scratch/before"
}
ShellIntegrationTests
)GUIDE_NATIVE";
    /// Writing a recipe is a preview; the native shell is responsible for executing it.
    std::cout << script;
    return std::cout ? 0 : 1;
}
