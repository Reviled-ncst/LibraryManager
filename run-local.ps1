# Builds and runs the app locally using a temporary executable, then deletes it.
# Usage: powershell -ExecutionPolicy Bypass -File .\run-local.ps1

Set-StrictMode -Version Latest
$ErrorActionPreference = "Stop"

Set-Location -Path $PSScriptRoot

$compiler = "C:\MINGW\mingw32\bin\g++.exe"
if (-not (Test-Path $compiler)) {
    throw "Compiler not found at $compiler"
}

$tempExe = Join-Path $env:TEMP "library_manager_temp.exe"

& $compiler -std=c++11 main.cpp Book.cpp Magazine.cpp LibraryManager.cpp FileManager.cpp -o $tempExe
if ($LASTEXITCODE -ne 0) {
    throw "Build failed."
}

try {
    & $tempExe
}
finally {
    if (Test-Path $tempExe) {
        Remove-Item $tempExe -Force
    }
}
