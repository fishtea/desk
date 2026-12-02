$ErrorActionPreference='Stop'
$root=Resolve-Path "$PSScriptRoot\.."
$files=@("$root\CMakeLists.txt","$root\build-release.ps1") + @(Get-ChildItem "$root\include","$root\src" -File -Include *.h,*.cpp | ForEach-Object FullName)
foreach($file in $files){$text=Get-Content -LiteralPath $file -Raw;if($text -match '(?i)python|\.py'){throw "formal C++ path contains Python reference: $file"}}
if(@(Get-ChildItem (Resolve-Path "$root\..") -Recurse -File -Filter '*.py' -ErrorAction SilentlyContinue).Count){throw 'workspace contains Python source files'}
$required=@('native_engine.cpp','native_archive.cpp','native_pdf.cpp','native_security.cpp','native_quarantine.cpp','native_document.cpp','native_search.cpp','native_knowledge.cpp','native_ocr.cpp')
foreach($name in $required){if(-not(Test-Path "$root\src\$name")){throw "missing native source: $name"}}
Write-Output "Native C++ build audit OK: no Python runtime references; $($required.Count) native sources present."
