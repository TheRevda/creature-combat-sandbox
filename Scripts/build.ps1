param(
    [ValidateSet('Editor','Content','Package')][string]$Task = 'Editor',
    [string]$EngineRoot = 'C:\Program Files\Epic Games\UE_5.7',
    [string]$ArchiveDirectory = ''
)
$ErrorActionPreference = 'Stop'
$projectRoot = Split-Path -Parent $PSScriptRoot
$projectFile = Join-Path $projectRoot 'CreatureSandbox.uproject'
if (!$ArchiveDirectory) { $ArchiveDirectory = Join-Path $projectRoot 'Releases\0.2.0' }
if ($Task -eq 'Editor') {
    & "$EngineRoot\Engine\Build\BatchFiles\Build.bat" CreatureSandboxEditor Win64 Development "-Project=$projectFile" -WaitMutex -NoHotReload
} elseif ($Task -eq 'Content') {
    & "$EngineRoot\Engine\Binaries\Win64\UnrealEditor-Cmd.exe" $projectFile -run=pythonscript "-script=$PSScriptRoot\create_content.py" -unattended -nullrhi -nosplash
} else {
    & "$EngineRoot\Engine\Build\BatchFiles\RunUAT.bat" BuildCookRun "-project=$projectFile" -noP4 -platform=Win64 -clientconfig=Development -build -cook -stage -pak -package -archive "-archivedirectory=$ArchiveDirectory" -unattended -utf8output
}
if ($LASTEXITCODE -ne 0) { throw "Unreal $Task step failed with exit code $LASTEXITCODE" }
