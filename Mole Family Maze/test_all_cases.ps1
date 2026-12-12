# Run every public/private case once and report failures with a nonzero exit code.
# Paths are relative to this script's directory, or absolute.
# .\test_all_cases.ps1 solution.exe
# .\test_all_cases.ps1 solution.py -PythonExecutable python3

[CmdletBinding()]
param(
    [Parameter(Mandatory = $true, Position = 0)]
    [string]$ExecutableName,
    [string]$PythonExecutable
)

$ErrorActionPreference = 'Stop'

function Normalize-Output([string]$Value) {
    # Preserve spaces and letter case; ignore CRLF/LF differences and final newlines.
    return ($Value -replace '\r\n?', "`n").TrimEnd([char[]]"`n")
}

try {
    $programPath = $ExecutableName
    if (![IO.Path]::IsPathRooted($programPath)) {
        $programPath = Join-Path $PSScriptRoot $programPath
    }
    $programPath = (Get-Item -LiteralPath $programPath).FullName
    $isPython = [IO.Path]::GetExtension($programPath) -ieq '.py'
    if ($isPython) {
        if (!$PythonExecutable) {
            $pythonCommand = Get-Command python3, python -CommandType Application -ErrorAction SilentlyContinue |
                Select-Object -First 1
            if (!$pythonCommand) { throw 'Python was not found. Specify -PythonExecutable.' }
            $PythonExecutable = $pythonCommand.Source
        }
        $pythonPath = (Get-Command $PythonExecutable -CommandType Application).Source
    }

    $testFiles = @()
    foreach ($directory in 'public_test_case', 'private_test_case') {
        $caseDirectory = Join-Path $PSScriptRoot $directory
        $files = @(Get-ChildItem -LiteralPath $caseDirectory -Filter '*.in' -File |
            Sort-Object { [int]$_.BaseName })
        if ($files.Count -eq 0) { throw "No test cases found in $caseDirectory." }
        $testFiles += $files
    }
} catch {
    Write-Host $_.Exception.Message -ForegroundColor Red
    exit 1
}

$failed = 0
$times = @()
foreach ($testFile in $testFiles) {
    $caseName = "$($testFile.Directory.Name)/$($testFile.Name)"
    $timer = [Diagnostics.Stopwatch]::StartNew()
    try {
        $answerFile = [IO.Path]::ChangeExtension($testFile.FullName, '.ans')
        if (!(Test-Path -LiteralPath $answerFile -PathType Leaf)) {
            throw "Missing expected output: $answerFile"
        }

        $global:LASTEXITCODE = 0
        if ($isPython) {
            $actualLines = @(Get-Content -LiteralPath $testFile.FullName |
                & $pythonPath $programPath)
        } else {
            $actualLines = @(Get-Content -LiteralPath $testFile.FullName |
                & $programPath)
        }
        if ($LASTEXITCODE -ne 0) { throw "Program exited with code $LASTEXITCODE." }

        $actual = Normalize-Output ([string]::Join("`n", [string[]]$actualLines))
        $expected = Normalize-Output ([IO.File]::ReadAllText($answerFile))
        if (![string]::Equals($actual, $expected, [StringComparison]::Ordinal)) {
            throw 'Output does not match the answer file.'
        }
        $timer.Stop()
        Write-Host ("PASS {0} ({1:F2} ms)" -f $caseName, $timer.Elapsed.TotalMilliseconds) -ForegroundColor Green
    } catch {
        $failed++
        $timer.Stop()
        Write-Host ("FAIL {0} ({1:F2} ms): {2}" -f $caseName, $timer.Elapsed.TotalMilliseconds, $_.Exception.Message) -ForegroundColor Red
    }
    $times += $timer.Elapsed.TotalMilliseconds
}

$statistics = $times | Measure-Object -Sum -Average -Minimum -Maximum
Write-Host ("`n{0}/{1} passed; total {2:F2} ms, average {3:F2} ms, min {4:F2} ms, max {5:F2} ms" -f
    ($testFiles.Count - $failed), $testFiles.Count, $statistics.Sum, $statistics.Average, $statistics.Minimum, $statistics.Maximum)
if ($failed -gt 0) { exit 1 }
exit 0

