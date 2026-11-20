[CmdletBinding()]
param(
    [Parameter(Mandatory = $true)] [string[]] $InputPath,
    [Parameter(Mandatory = $true)] [string] $OutputDirectory,
    [string] $Converter,
    [string] $ReportPath,
    [switch] $Overwrite,
    [switch] $RepairCompoundPendulum
)

# Each native parser runs in a separate process. An assertion/access violation
# on an unsupported legacy file becomes a per-file failure, not a lost batch.
Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
if (-not $Converter) {
    $Converter = Join-Path $PSScriptRoot '../build-vs/Debug/asmt_convert.exe'
}
$executable = (Get-Item -LiteralPath $Converter).FullName
$sources = @(
    foreach ($path in $InputPath) {
        $item = Get-Item -LiteralPath $path
        if ($item.PSIsContainer) {
            Get-ChildItem -LiteralPath $item.FullName -Filter '*.asmt' -File
        } elseif ($item.Extension -ieq '.asmt') {
            $item
        } else {
            throw "Expected an .asmt file or directory: $path"
        }
    }
) | Sort-Object -Property FullName -Unique
if (@($sources).Count -eq 0) { throw 'No .asmt input files found.' }
$duplicates = @($sources | Group-Object -Property Name | Where-Object Count -gt 1)
if ($duplicates.Count) { throw 'Inputs contain duplicate filenames; use separate output directories.' }
$destination = [System.IO.Path]::GetFullPath($OutputDirectory)
foreach ($source in $sources) {
    $outputPath = Join-Path $destination $source.Name
    if ([string]::Equals($source.FullName, $outputPath, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw "Output would replace a source: $outputPath"
    }
}
New-Item -ItemType Directory -Path $destination -Force | Out-Null
if (-not $ReportPath) {
    $ReportPath = Join-Path $destination ('conversion-report-' + (Get-Date -Format 'yyyyMMdd-HHmmss-fff') + '.json')
}
$report = [System.IO.Path]::GetFullPath($ReportPath)
if (Test-Path -LiteralPath $report) { throw "Report already exists: $report" }
if ([System.IO.Path]::GetExtension($report) -ne '.json') { throw 'ReportPath must end in .json.' }
foreach ($source in $sources) {
    if ([string]::Equals((Join-Path $destination $source.Name), $report, [System.StringComparison]::OrdinalIgnoreCase)) {
        throw 'Report and converted output paths must differ.'
    }
}
$records = [System.Collections.Generic.List[object]]::new()
$failed = 0
foreach ($source in $sources) {
    $outputPath = Join-Path $destination $source.Name
    $beforeHash = (Get-FileHash -LiteralPath $source.FullName -Algorithm SHA256).Hash
    $record = [ordered]@{
        File = $source.Name; Status = ''; SourceSHA256 = $beforeHash
        ConvertedSHA256 = $null; Details = ''; Repairs = @()
    }
    if ((Test-Path -LiteralPath $outputPath) -and -not $Overwrite) {
        $record.Status = 'SKIPPED'
        $record.Details = 'Destination exists; use -Overwrite to reconvert and verify.'
        $records.Add([pscustomobject]$record)
        Write-Host "SKIPPED $($source.Name): destination exists"
        continue
    }
    $candidate = Join-Path $destination ('.' + $source.Name + '.' + [guid]::NewGuid().ToString('N') + '.tmp')
    try {
        $nativeArguments = @($source.FullName, $candidate)
        if ($RepairCompoundPendulum -and $source.Name -ceq 'CompoundPendulum.asmt') {
            $nativeArguments += '--repair-compound-pendulum'
            $record.Repairs = @('Known CompoundPendulum structural repairs and animation defaults; see CONVERSION.txt')
        }
        # Windows PowerShell represents redirected native stderr as ErrorRecords.
        $ErrorActionPreference = 'Continue'
        $messages = @(& $executable @nativeArguments 2>&1)
        $nativeExitCode = $LASTEXITCODE
        $ErrorActionPreference = 'Stop'
        $record.Details = ($messages | ForEach-Object { $_.ToString() }) -join "`n"
        if ($nativeExitCode -ne 0) { throw "Native converter exit code $nativeExitCode. $($record.Details)" }
        if ((Get-FileHash -LiteralPath $source.FullName -Algorithm SHA256).Hash -ne $beforeHash) {
            throw 'Source changed during conversion; staged output was not replaced.'
        }
        $record.ConvertedSHA256 = (Get-FileHash -LiteralPath $candidate -Algorithm SHA256).Hash
        Move-Item -LiteralPath $candidate -Destination $outputPath -Force:$Overwrite
        $record.Status = 'PASS'
        Write-Host $record.Details
    } catch {
        $record.Status = 'FAIL'
        $record.ConvertedSHA256 = $null
        $record.Details = $_.Exception.Message
        $failed++
        Write-Host "FAIL $($source.Name): $($record.Details)"
    } finally {
        $ErrorActionPreference = 'Stop'
        if (Test-Path -LiteralPath $candidate) { Remove-Item -LiteralPath $candidate }
    }
    $records.Add([pscustomobject]$record)
}
[System.IO.File]::WriteAllText($report, (ConvertTo-Json -InputObject @($records.ToArray()) -Depth 5), [System.Text.UTF8Encoding]::new($false))
Write-Host "Report: $report"
if ($failed) { throw "$failed file(s) failed; originals and existing staged copies were retained." }
