//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.05.06] PosixShortcutInstaller — complete worked example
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
/// Build target: guide_3_05_06

/// This C++ view emits the exact native companion. Run the .ps1 or .sh file with the documented
/// arguments when studying the shell operations themselves.
#include <iostream>
#include <string_view>

int main() {
    /// A raw string preserves shell quotes, dollar signs and newlines verbatim.
    constexpr std::string_view script = R"GUIDE_NATIVE(#!/bin/sh
set -eu
[ "$#" -eq 4 ] || exit 2
action=$1 host=$2 rc=$3 directory=$4
case "$action" in preview|install|remove) ;; *) exit 2 ;; esac
case "$host" in bash|zsh) ;; *) exit 2 ;; esac
case "$rc" in /*) ;; *) exit 2 ;; esac
case "$directory" in /*) ;; *) exit 2 ;; esac
case "$directory" in *'
'*) exit 2 ;; esac
[ -d "$directory" ] && [ -f "$rc" ] && [ ! -L "$rc" ] || exit 2
if [ -s "$rc" ]; then
    last=$(tail -c 1 "$rc" | od -An -tu1 | tr -d '[:space:]')
    [ "$last" = 10 ] || { echo "Expected a final newline" >&2; exit 2; }
fi
shell_quote() {
    printf "'"
    printf '%s' "$1" | sed "s/'/'\\\\''/g"
    printf "'"
}
ShellFunctionWriter() {
    awk '
    $0 == "# BEGIN CCREF SHORTCUTS" {
        if (inside || seen++) { bad = 1; exit }
        inside = 1
        next
    }
    $0 == "# END CCREF SHORTCUTS" {
        if (!inside) { bad = 1; exit }
        inside = 0
        next
    }
    !inside { print }
    END { if (bad || inside) exit 42 }
    ' "$1" || return $?
    if [ "$action" != remove ]; then
        printf '%s\n' '# BEGIN CCREF SHORTCUTS'
        printf 'goto_proj() { builtin cd -- '
        shell_quote "$directory"
        printf '; }\n%s\n' '# END CCREF SHORTCUTS'
    fi
}
PosixShortcutInstaller() {
if [ "$action" = preview ]; then ShellFunctionWriter "$rc"; return; fi
umask 077
lock="$rc.ccref-lock"
mkdir "$lock" || { echo "Startup file is busy" >&2; exit 3; }
cleanup() {
    rm -f "$lock/original" "$lock/stage"
    rmdir "$lock"
}
trap cleanup EXIT
trap 'exit 4' HUP INT TERM
[ -f "$rc" ] && [ ! -L "$rc" ] || exit 2
cp -p "$rc" "$lock/original"
cp -p "$lock/original" "$lock/stage"
ShellFunctionWriter "$lock/original" > "$lock/stage"
"$host" -n "$lock/stage"
if ! cmp -s "$rc" "$lock/original"; then
    echo "Startup file changed" >&2
    exit 3
fi
if ! cmp -s "$rc" "$lock/stage"; then
    mv -f "$lock/stage" "$rc"
fi
}
PosixShortcutInstaller
)GUIDE_NATIVE";
    /// Writing a recipe is a preview; the native shell is responsible for executing it.
    std::cout << script;
    return std::cout ? 0 : 1;
}
