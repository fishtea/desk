$ErrorActionPreference = 'Stop'
$root = Resolve-Path "$PSScriptRoot\.."
$cmake = Get-Content "$root\CMakeLists.txt" -Raw
$rc = Get-Content "$root\version.rc.in" -Raw
if ($cmake -notmatch 'project\(AIFileManager VERSION 1\.0\.0') { throw 'CMake project version is not 1.0.0' }
if ($cmake -notmatch 'CPACK_PACKAGE_VERSION "1\.0\.0"') { throw 'CPack version is not 1.0.0' }
if ($rc -notmatch 'FILEVERSION 1,0,0,0' -or $rc -notmatch 'PRODUCTVERSION 1,0,0,0') { throw 'Windows resource version is not 1.0.0' }
Write-Output 'Release metadata audit OK: version 1.0.0 is consistent.'
