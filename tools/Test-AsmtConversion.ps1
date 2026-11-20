[CmdletBinding()]
param(
    [string] $Converter
)

Set-StrictMode -Version Latest
$ErrorActionPreference = 'Stop'
if (-not $Converter) {
    $Converter = Join-Path $PSScriptRoot '../build-vs/Debug/asmt_convert.exe'
}
$executable = (Get-Item -LiteralPath $Converter).FullName
& $executable --self-test
if ($LASTEXITCODE -ne 0) { throw 'Native self-test failed.' }
$root = Join-Path ([System.IO.Path]::GetTempPath()) ('asmt-conversion-' + [guid]::NewGuid().ToString('N'))
$inputFolder = Join-Path $root 'input'
$outputFolder = Join-Path $root 'output'
New-Item -ItemType Directory -Path $inputFolder -Force | Out-Null
$source = Join-Path $inputFolder 'good assembly.asmt'
Copy-Item -LiteralPath (Join-Path $PSScriptRoot '../testapp/ASMT/Assembly1.asmt') -Destination $source
$originalHash = (Get-FileHash -LiteralPath $source).Hash
[System.IO.File]::WriteAllText((Join-Path $inputFolder 'bad.asmt'), "unsupported header`nAssembly`n")
New-Item -ItemType Directory -Path (Join-Path $inputFolder 'nested') | Out-Null
[System.IO.File]::WriteAllText((Join-Path $inputFolder 'nested/ignored.asmt'), 'invalid nested file')
$report = Join-Path $root 'directory.json'
$rejected = $false
try {
    & (Join-Path $PSScriptRoot 'Convert-Asmt.ps1') -InputPath $inputFolder -OutputDirectory $outputFolder -Converter $executable -ReportPath $report
} catch { $rejected = $true }
if (-not $rejected) { throw 'Batch with unsupported input should fail.' }
$records = Get-Content -LiteralPath $report -Raw | ConvertFrom-Json
if ($records.Count -ne 2 -or @($records | Where-Object Status -eq 'PASS').Count -ne 1 -or
    @($records | Where-Object Status -eq 'FAIL').Count -ne 1) { throw 'Per-file failure isolation or directory selection failed.' }
if (Test-Path -LiteralPath (Join-Path $outputFolder 'bad.asmt')) { throw 'Failed input produced a staged file.' }
$output = Join-Path $outputFolder 'good assembly.asmt'
if (-not (Test-Path -LiteralPath $output)) { throw 'Good file after failed input was not converted.' }
if ([System.IO.File]::ReadAllLines($output)[0] -cne 'FreeCADMbD') {
    throw 'Converted output must use the FreeCADMbD header.'
}
& (Join-Path $PSScriptRoot 'Convert-Asmt.ps1') -InputPath $source -OutputDirectory $outputFolder -Converter $executable -ReportPath (Join-Path $root 'skip.json')
$skip = Get-Content -LiteralPath (Join-Path $root 'skip.json') -Raw | ConvertFrom-Json
if ($skip.Count -ne 1 -or $skip[0].Status -ne 'SKIPPED') { throw 'Existing output was not skipped.' }
$convertedHash = (Get-FileHash -LiteralPath $output).Hash
& (Join-Path $PSScriptRoot 'Convert-Asmt.ps1') -InputPath $source -OutputDirectory $outputFolder -Converter $executable -ReportPath (Join-Path $root 'overwrite.json') -Overwrite
if ((Get-FileHash -LiteralPath $output).Hash -ne $convertedHash) { throw 'Overwrite produced different content.' }
$rejected = $false
try {
    & (Join-Path $PSScriptRoot 'Convert-Asmt.ps1') -InputPath $source -OutputDirectory $inputFolder -Converter $executable
} catch { $rejected = $true }
if (-not $rejected -or (Get-FileHash -LiteralPath $source).Hash -ne $originalHash) { throw 'Source protection failed.' }
$duplicateFolder = Join-Path $root 'duplicate'
New-Item -ItemType Directory -Path $duplicateFolder | Out-Null
$duplicate = Join-Path $duplicateFolder 'good assembly.asmt'
Copy-Item -LiteralPath $source -Destination $duplicate
$rejected = $false
try {
    & (Join-Path $PSScriptRoot 'Convert-Asmt.ps1') -InputPath $source,$duplicate -OutputDirectory $outputFolder -Converter $executable
} catch { $rejected = $true }
if (-not $rejected) { throw 'Duplicate destination names were accepted.' }
$limitSource = (Get-Item -LiteralPath (Join-Path $PSScriptRoot '../testapp/ASMT/runPreDrag.asmt')).FullName
$limitHash = (Get-FileHash -LiteralPath $limitSource).Hash
$limitOutput = Join-Path $root 'empty-motion-joint.asmt'
& $executable $limitSource $limitOutput
if ($LASTEXITCODE -ne 0) { throw 'Native conversion of marker-based limits failed.' }
$limitLines = [System.IO.File]::ReadAllLines($limitOutput)
$emptyValues = 0
for ($i = 0; $i -lt $limitLines.Length - 1; $i++) {
    if ($limitLines[$i].Trim() -eq 'MotionJoint' -and $limitLines[$i + 1] -ceq "`t`t`t`t`t") { $emptyValues++ }
}
if ($emptyValues -ne 2) { throw 'The two empty MotionJoint values were not preserved.' }
if ((Get-FileHash -LiteralPath $limitSource).Hash -ne $limitHash) { throw 'Limit source changed.' }
Write-Host 'PASS batch directory/file selection, paths with spaces, failure isolation, skip/overwrite, duplicate detection, source protection.'
Write-Host 'PASS native conversion and preservation of two marker-based limits with empty MotionJoint values.'
Write-Host "Test artifacts retained at $root"
