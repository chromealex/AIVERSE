# Puts the x64 Visual C++ environment (cl, link, INCLUDE, LIB) into the following steps: Ninja needs it,
# the Visual Studio generator finds it by itself.
$ErrorActionPreference = 'Stop'
$vswhere = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer\vswhere.exe"
$vs = & $vswhere -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
if (-not $vs) { throw 'Visual C++ tools not found' }
$before = @{}
Get-ChildItem env: | ForEach-Object { $before[$_.Name] = $_.Value }
cmd /c "`"$vs\VC\Auxiliary\Build\vcvars64.bat`" >nul && set" | ForEach-Object {
    $name, $value = $_ -split '=', 2
    if ($before[$name] -ne $value) { "$name=$value" | Out-File $env:GITHUB_ENV -Append -Encoding utf8 }
}
if ($LASTEXITCODE -ne 0) { throw 'vcvars64.bat failed' }
