#!/usr/bin/env bash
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
