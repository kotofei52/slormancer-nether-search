# Builds NetherSearch.dll (The Slormancer, Aurie + YYToolkit 5 + SlormAPI 2.x).
# Usage:  powershell -ExecutionPolicy Bypass -File build.ps1
# Needs a MinGW-w64 g++ (x86_64). Override the compiler with $env:CXX.
$here = Split-Path -Parent $MyInvocation.MyCommand.Path
$cxx = if ($env:CXX) { $env:CXX } else { "C:\Apps\MinGW\bin\g++.exe" }
if (-not (Test-Path $cxx)) { Write-Error "g++ not found: $cxx (set CXX)"; exit 1 }

$log = Join-Path $env:TEMP "nethersearch-build.log"
Push-Location $here
try {
    $out = & $cxx -std=c++20 -O2 -DNDEBUG -fpermissive -shared -static-libgcc -static-libstdc++ `
        -Iinclude -o NetherSearch.dll src/ModuleMain.cpp include/YYToolkit/YYTK_Shared_Types.cpp `
        -ld3d11 -ldxgi -luser32 -lole32 -ladvapi32 -luuid 2>&1
    $out | Set-Content -Encoding UTF8 $log
    $errors = $out | Select-String -Pattern ' error:|fatal error:'
    if ($errors) { $errors | Select-Object -First 10 | ForEach-Object { Write-Output $_.Line }; exit 1 }
    if (-not (Test-Path .\NetherSearch.dll)) { Write-Error "no NetherSearch.dll produced, see $log"; exit 1 }
    $dll = Get-Item .\NetherSearch.dll
    $hash = (Get-FileHash $dll.FullName -Algorithm SHA256).Hash.ToLower()
    Write-Output ("built {0} ({1} bytes) sha256={2}" -f $dll.Name, $dll.Length, $hash)
}
finally {
    Pop-Location
}
