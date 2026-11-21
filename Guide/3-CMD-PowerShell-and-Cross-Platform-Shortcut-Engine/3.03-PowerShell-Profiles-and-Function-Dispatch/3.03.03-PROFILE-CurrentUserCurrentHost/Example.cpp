//! ============================================================================
//! C AND C++ REFERENCE GUIDE
//! [3.03.03] $PROFILE.CurrentUserCurrentHost — complete worked example
//! ============================================================================
/// Read Reference.cpp for the exact declaration, parameters and error contract.
/// Workflow: Review the preview first. The script preserves unrelated UTF-8 text, validates
/// syntax and makes a backup when replacing an existing profile. Use powershell.exe for Windows
/// PowerShell 5.1.
/// Expected result: Review the preview first. The script preserves unrelated UTF-8 text,
/// validates syntax and makes a backup when replacing an existing profile. Use powershell.exe for
/// Windows PowerShell 5.1.
/// The surrounding APIs are kept here so this entry includes complete initialization, useful work
/// and cleanup. The //# focus note marks this entry inside that workflow.
/// Maintained workflow source: Guide/Examples/powershell_profile/install.ps1
/// Platform: Windows PowerShell 5.1 and PowerShell 7 on Windows, Linux and macOS
/// Build target: guide_3_03_03

/// This C++ view emits the exact native companion. Run the .ps1 or .sh file with the documented
/// arguments when studying the shell operations themselves.
#include <iostream>
#include <string_view>

int main() {
    /// A raw string preserves shell quotes, dollar signs and newlines verbatim.
    constexpr std::string_view script = R"GUIDE_NATIVE(param(
    [ValidateSet('Preview','Install','Remove')][string] $Action = 'Preview',
    [ValidateSet('AllHosts','CurrentHost')][string] $Scope = 'CurrentHost',
    [Parameter(Mandatory)][string] $Directory,
    [string] $ProfilePath,
    [switch] $SessionAlias
)
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'

function PowerShellProfileWriter {
    $target = if ($ProfilePath) { [IO.Path]::GetFullPath($ProfilePath) }
        elseif ($Scope -eq 'AllHosts') { $PROFILE.CurrentUserAllHosts }
        else { $PROFILE.CurrentUserCurrentHost }
    if (-not [IO.Path]::IsPathRooted($Directory)) { throw 'Use an absolute directory.' }
    if (-not (Test-Path -LiteralPath $Directory -PathType Container)) {
        throw 'Directory does not exist.'
    }
    if ($Directory -match '[\x00\r\n]') { throw 'Invalid directory characters.' }
    $parent = Split-Path -Parent $target
    $lock = $null
    $stage = $null
    try {
        if ($Action -ne 'Preview') {
            [void][IO.Directory]::CreateDirectory($parent)
            $lock = [IO.File]::Open("$target.ccref-lock", 'CreateNew', 'Write', 'None')
        }
        $exists = [IO.File]::Exists($target)
        if ($exists) {
            $info = Get-Item -LiteralPath $target -Force
            if (($info.Attributes -band [IO.FileAttributes]::ReparsePoint) -ne 0) {
                throw 'Use a regular startup file.'
            }
            if ($info.Length -gt 1MB) { throw 'Profile exceeds size budget.' }
        }
        [byte[]] $oldBytes = @()
        if ($exists) { $oldBytes = [IO.File]::ReadAllBytes($target) }
        if ($oldBytes.Length -gt 1MB) { throw 'Profile exceeds size budget.' }
        $hadBom = $oldBytes.Length -ge 3 -and $oldBytes[0] -eq 239 -and
                  $oldBytes[1] -eq 187 -and $oldBytes[2] -eq 191
        $offset = if ($hadBom) { 3 } else { 0 }
        $decoder = [Text.UTF8Encoding]::new($false, $true)
        $old = $decoder.GetString($oldBytes, $offset, $oldBytes.Length - $offset)
        if ($old.Contains([char]0)) { throw 'This editor expects UTF-8 profile text.' }
        $nl = if ($old.Contains("`r`n") -or (-not $exists -and $env:OS -eq 'Windows_NT')) {
            "`r`n"
        } else { "`n" }

        $begin = '# BEGIN CCREF SHORTCUTS'
        $end = '# END CCREF SHORTCUTS'
        $starts = [regex]::Matches($old, "(?m)^$begin\r?$")
        $ends = [regex]::Matches($old, "(?m)^$end(?:\r?\n|$)")
        if ($starts.Count -ne $ends.Count -or $starts.Count -gt 1) {
            throw 'Managed markers conflict.'
        }
        $body = $old
        if ($starts.Count -eq 1) {
            if ($starts[0].Index -ge $ends[0].Index) { throw 'Marker order.' }
            $from = $starts[0].Index
            if ($from -gt 0 -and $old[$from-1] -eq "`n") {
                $from--
                if ($from -gt 0 -and $old[$from-1] -eq "`r") { $from-- }
            }
            $body = $old.Remove($from, $ends[0].Index + $ends[0].Length - $from)
        }
        $literal = "'" + $Directory.Replace("'", "''") + "'"
        $function = "function goto-proj { Set-Location -LiteralPath $literal -ErrorAction Stop }"
        $block = $begin + $nl + $function + $nl + $end + $nl
        if ($Action -eq 'Preview') {
            [pscustomobject]@{ Path = $target; Add = $block; Policy = Get-ExecutionPolicy }
            return
        }
        if ($Action -eq 'Remove' -and $starts.Count -eq 0) { return }
        $next = if ($Action -eq 'Remove') { $body }
            elseif ($starts.Count -eq 1) {
                $old.Substring(0, $starts[0].Index) + $block +
                    $old.Substring($ends[0].Index + $ends[0].Length)
            } else { $body + $nl + $block }
        if ($next -ceq $old) { return }
        $tokens = $null
        $errors = $null
        [void][System.Management.Automation.Language.Parser]::ParseInput(
            $next, [ref]$tokens, [ref]$errors)
        if ($errors.Count -ne 0) { throw "Profile parse failure: $($errors[0].Message)" }

        $id = [Guid]::NewGuid().ToString('N')
        $stage = Join-Path $parent ".ccref-$id.tmp"
        $backup = Join-Path $parent ".ccref-$id.backup"
        $encoder = [Text.UTF8Encoding]::new(($hadBom -or -not $exists), $true)
        $file = [IO.File]::Open($stage, 'CreateNew', 'Write', 'None')
        try {
            [byte[]] $bytes = $encoder.GetPreamble() + $encoder.GetBytes($next)
            $file.Write($bytes, 0, $bytes.Length)
            $file.Flush($true)
        } finally { $file.Dispose() }
        if ($exists) {
            $live = [IO.File]::ReadAllBytes($target)
            if ([Convert]::ToBase64String($live) -cne [Convert]::ToBase64String($oldBytes)) {
                throw 'Profile changed during the edit.'
            }
            [IO.File]::Replace($stage, $target, $backup)
            Write-Output "Backup $backup"
        } else { [IO.File]::Move($stage, $target) }
    } finally {
        if ($stage -and [IO.File]::Exists($stage)) { [IO.File]::Delete($stage) }
        if ($null -ne $lock) {
            $lock.Dispose()
            [IO.File]::Delete("$target.ccref-lock")
        }
    }
}
PowerShellProfileWriter
# A function carries arguments and a body; an alias only names an existing command.
# Dot-source this installer with -SessionAlias to affect the caller's session.
if ($SessionAlias) {
    # Capture this invocation's directory rather than borrowing a mutable caller variable.
    $navigate = { Set-Location -LiteralPath $Directory -ErrorAction Stop }.GetNewClosure()
    Set-Item -Path Function:goto-proj -Value $navigate
    Set-Alias -Name gp -Value goto-proj -Scope Local
}
)GUIDE_NATIVE";
    /// Writing a recipe is a preview; the native shell is responsible for executing it.
    std::cout << script;
    return std::cout ? 0 : 1;
}
