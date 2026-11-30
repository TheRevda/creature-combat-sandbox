param([string]$PackageRoot = (Join-Path (Split-Path -Parent $PSScriptRoot) 'Releases\0.2.0\Windows'))
$ErrorActionPreference = 'Stop'
$executable = Join-Path $PackageRoot 'CreatureSandbox\Binaries\Win64\CreatureSandbox.exe'
if (!(Test-Path -LiteralPath $executable)) { throw 'Build the Windows package first.' }
$logFile = Join-Path (Split-Path -Parent $PSScriptRoot) 'Saved\smoke-test.log'
$gameProcess = Start-Process -FilePath $executable -ArgumentList @('-nullrhi','-nosound','-unattended','-SandboxSmokeTest',"-abslog=`"$logFile`"") -WindowStyle Hidden -PassThru
if (!$gameProcess.WaitForExit(60000)) {
    $gameProcess.Kill()
    throw 'The packaged integration check timed out after 60 seconds.'
}
$gameProcess.Refresh()
$logText = Get-Content -LiteralPath $logFile -Raw
Get-Content -LiteralPath $logFile | Select-String 'SANDBOX_CHECK|SANDBOX_SMOKE_RESULT'
if ($gameProcess.ExitCode -ne 0 -or $logText -notmatch 'SANDBOX_SMOKE_RESULT failures=0') {
    throw "Packaged integration check failed (exit $($gameProcess.ExitCode)). See $logFile"
}
