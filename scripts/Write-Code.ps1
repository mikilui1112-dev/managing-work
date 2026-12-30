[CmdletBinding()]
param(
    [ValidateSet("HTML", "SQL")]
    [string]$Type,

    [string]$Path
)

$ErrorActionPreference = "Stop"

if (-not $Type) {
    Write-Host ""
    Write-Host "Choose a file type:"
    Write-Host "  1. HTML"
    Write-Host "  2. SQL"

    $choice = Read-Host "Enter 1 or 2"
    $Type = switch ($choice.Trim()) {
        "1" { "HTML" }
        "2" { "SQL" }
        default {
            throw "Please enter 1 or 2."
        }
    }
}

$defaultFileName = if ($Type -eq "HTML") { "index.html" } else { "query.sql" }

if (-not $Path) {
    $Path = Read-Host "Output file name (press Enter for $defaultFileName)"
    if ([string]::IsNullOrWhiteSpace($Path)) {
        $Path = $defaultFileName
    }
}

if ([System.IO.Path]::GetExtension($Path).Length -eq 0) {
    $extension = if ($Type -eq "HTML") { ".html" } else { ".sql" }
    $Path = "$Path$extension"
}

$lines = [System.Collections.Generic.List[string]]::new()

Write-Host ""
Write-Host "Interactive $Type editor"
Write-Host "Enter code on each prompt. Commands:"
Write-Host "  .save    Save the file"
Write-Host "  .clear   Remove all typed lines"
Write-Host "  .cancel  Close without saving"
Write-Host "  .help    Show these commands"
Write-Host ""

while ($true) {
    $characterCount = ($lines | Measure-Object -Property Length -Sum).Sum
    if ($null -eq $characterCount) {
        $characterCount = 0
    }

    $line = Read-Host "$Type [$($lines.Count) lines, $characterCount chars]>"
    $command = $line.Trim().ToLowerInvariant()

    if ($command -eq ".save") {
        break
    }
    elseif ($command -eq ".clear") {
        $lines.Clear()
        Write-Host "Cleared typed code."
    }
    elseif ($command -eq ".cancel") {
        Write-Host "Canceled. No file was saved."
        return
    }
    elseif ($command -eq ".help") {
        Write-Host ".save = save | .clear = clear | .cancel = cancel | .help = commands"
    }
    else {
        $lines.Add($line)
    }
}

$fullPath = [System.IO.Path]::GetFullPath($Path)
$parentDirectory = [System.IO.Path]::GetDirectoryName($fullPath)

if (-not [string]::IsNullOrWhiteSpace($parentDirectory)) {
    [System.IO.Directory]::CreateDirectory($parentDirectory) | Out-Null
}

[System.IO.File]::WriteAllLines(
    $fullPath,
    $lines,
    [System.Text.UTF8Encoding]::new($false)
)

Write-Host "Saved $fullPath"
