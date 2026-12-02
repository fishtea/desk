$ErrorActionPreference='Stop'
$root=Resolve-Path "$PSScriptRoot\.."
$engine=Get-Content "$root\src\native_engine.cpp" -Raw
$workers=Get-ChildItem "$root\src" -Filter '*worker.cpp' | Get-Content -Raw
$commands=[regex]::Matches($workers,'"([a-z]+-[a-z-]+)"') | ForEach-Object {$_.Groups[1].Value} | Where-Object {$_ -ne 'native-engine'} | Sort-Object -Unique
$missing=@($commands | Where-Object { $engine -notmatch [regex]::Escape(('"'+$_+'"')) })
if($missing.Count){throw "native command dispatch missing: $($missing -join ', ')"}
$capabilityBlock = [regex]::Match($engine, 'engine-capabilities[\s\S]*?return 0;').Value
$missingCapabilities = @($commands | Where-Object { $capabilityBlock -notmatch [regex]::Escape($_) })
if($missingCapabilities.Count){throw "engine capability list missing: $($missingCapabilities -join ', ')"}
Write-Output "Native command audit OK: $($commands.Count) Worker commands dispatched."
