# Exercise the packaged startup state machine without starting UI Automation.
$ErrorActionPreference = 'Stop'
$source = Join-Path $PSScriptRoot 'windows_project_launch.ps1'
$tokens = $errors = $null
$ast = [System.Management.Automation.Language.Parser]::ParseFile($source, [ref]$tokens, [ref]$errors)
if ($errors.Count) { throw 'Packaged launch script has a syntax error.' }
foreach ($name in 'Test-WorkspaceReady', 'Get-RequiredNativeModules', 'Get-StandaloneFailure', 'Get-WindowSettingsFailure') {
    $function = $ast.FindAll({param($n) $n -is [System.Management.Automation.Language.FunctionDefinitionAst]}, $true) |
        Where-Object { $_.Name -eq $name } | Select-Object -First 1
    if (!$function) { throw "Packaged launch script lacks $name." }
    . ([scriptblock]::Create($function.Extent.Text))
}
$clicks = [System.Collections.Generic.List[string]]::new()
function Invoke-Control($Element) { $clicks.Add($Element.Name) }
function Find-NamedControl($Root, $Label) { return $Root[$Label] }
function Control($Name, $Hidden = $false, $Width = 100) {
    return @{Name=$Name; Current=@{IsOffscreen=$Hidden; IsEnabled=$true; BoundingRectangle=@{Width=$Width}}}
}
$ui = @{Project=(Control 'Project'); Skip=(Control 'Skip'); 'Dock dock-center'=(Control 'dock')}
$deferred = $false
function Check($Expected) {
    if ((Test-WorkspaceReady $ui 'Project' ([ref]$script:deferred)) -ne $Expected) { throw 'Unexpected startup state.' }
}
Check $false
$ui.Remove('Skip')
Check $false
$ui.Later = Control 'Later'
Check $false
Check $false
if (!$deferred -or ($clicks -join ',') -ne 'Skip,Later') { throw 'Unexpected modal actions.' }
$ui.Remove('Later')
$ui.Remove('Dock dock-center')
Check $false
$ui['Dock dock-center'] = Control 'dock' $true
Check $false
$ui['Dock dock-center'] = Control 'dock' $false 0
Check $false
$ui['Dock dock-center'] = Control 'dock'
Check $true
$ui.Project = Control 'Project' $true
Check $false

# The packaged player has no demo native modules. Studio refuses such a launch before AiverseGame starts.
$repo = (Resolve-Path (Join-Path $PSScriptRoot '../../..')).Path
if (((Get-RequiredNativeModules (Join-Path $repo 'demos/order-upgrade')) -join ',') -ne 'courtyard') { throw 'Native module detection missed courtyard.' }
$stageScript = Get-Content (Join-Path $PSScriptRoot 'stage_windows_launch.ps1') -Raw
if ($stageScript -notmatch '(?m)^Copy-Item (demos/[\w-]+) \$project -Recurse') { throw 'Launch fixture copy not found.' }
$fixture = Join-Path $repo $Matches[1]
if ((Get-RequiredNativeModules $fixture).Count) { throw "Launch fixture $($Matches[1]) needs a native module the package lacks." }
if ((Get-Content (Join-Path $fixture 'game.json') -Raw | ConvertFrom-Json).PSObject.Properties['format']) {
    throw "Launch fixture $($Matches[1]) no longer opens migration review."
}
if ((Get-StandaloneFailure $false $null @('This Studio build lacks project native module: courtyard')) -notmatch 'did not start.*courtyard') {
    throw 'Refused launch lost the Studio error.'
}
if ((Get-StandaloneFailure $true 3 @()) -notmatch 'exited with code 3') { throw 'Player exit code was not reported.' }
if ((Get-StandaloneFailure $true $null @()) -ne 'The packaged standalone player did not open a window.') { throw 'Unexpected windowless message.' }
# game.json window: content size at the window's DPI, and no sizing frame for "fixed".
$fixed = [pscustomobject]@{mode='fixed'; width=960; height=540}
if (Get-WindowSettingsFailure $fixed 960 540 0x14CA0000 96) { throw 'A fixed 960x540 window was rejected.' }
if (Get-WindowSettingsFailure $fixed 1440 810 0x14CA0000 144) { throw 'A fixed window at 150% DPI was rejected.' }
if ((Get-WindowSettingsFailure $fixed 1280 720 0x14CA0000 96) -notmatch 'client width 1280 px, expected 960 points') { throw 'A wrong width was not named.' }
if ((Get-WindowSettingsFailure $fixed 960 600 0x14CA0000 96) -notmatch 'client height 600') { throw 'A wrong height was not named.' }
if ((Get-WindowSettingsFailure $fixed 960 540 0x14CF0000 96) -notmatch 'sizing frame or maximize box') { throw 'A resizable fixed window was accepted.' }
$windowed = [pscustomobject]@{mode='windowed'; width=960; height=540}
if (Get-WindowSettingsFailure $windowed 960 540 0x14CF0000 96) { throw 'A resizable windowed window was rejected.' }
if ((Get-WindowSettingsFailure $windowed 960 540 0x14CA0000 96) -notmatch 'lost its sizing frame') { throw 'A windowed window without a frame was accepted.' }
if (Get-WindowSettingsFailure ([pscustomobject]@{mode='maximized'}) 1024 700 0x15CF0000 96) { throw 'A maximized window was size-checked.' }
if ($null -ne (Get-WindowSettingsFailure $null 1 1 0 96)) { throw 'A project without a window block failed.' }
# The stage script must write the window block into the launch copy and require it, and run every CI-only parity step.
if ($stageScript -notmatch '-RequireWindowSettings') { throw 'The stage script does not require the game.json window check.' }
foreach ($step in '--panel-batch parity', 'editor_tool_ports.py', "mode='fixed'") {
    if (!$stageScript.Contains($step)) { throw "The stage script lost the ImGui removal parity step '$step'." }
}
Write-Output 'PASS standalone player window settings check names wrong sizes and frames'
Write-Output 'PASS Windows startup logic with delayed migration, duplicate title and dock visibility'

Write-Output 'PASS standalone fixture needs no native module and launch failures name their stage'
