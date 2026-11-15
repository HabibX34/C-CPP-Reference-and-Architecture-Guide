#!/bin/sh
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
