# 没有 CMake 时用这个脚本直接调 g++ 构建，方便 Windows 本地开发。
# 有 CMake 时优先用 CMake（见 README）。

param(
    [string]$Gxx = "g++",
    [string]$Out = "build"
)

$ErrorActionPreference = "Stop"
New-Item -ItemType Directory -Force -Path $Out | Out-Null

$core = @(Get-ChildItem -Path "src", "elements" -Filter *.cpp | ForEach-Object { $_.FullName })
$flags = @("-std=c++20", "-O2", "-Wall", "-Wextra", "-Wpedantic", "-I", "include")

function Build($target, $main, $exe) {
    Write-Host "==> $exe"
    & $Gxx @flags @core $main "-o" (Join-Path $Out $exe)
    if ($LASTEXITCODE -ne 0) { throw "build failed: $exe" }
}

Build "cirrus-demo" "tools/demo.cpp" "cirrus-demo.exe"
Build "cirrus-inspect" "tools/cirrus-inspect.cpp" "cirrus-inspect.exe"
Build "cirrus-tests" "tests/test_main.cpp" "cirrus-tests.exe"

Write-Host ""
Write-Host "built into $Out/"
