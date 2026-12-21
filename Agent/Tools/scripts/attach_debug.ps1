# 附加到 UE 进程并设置断点的脚本
param(
    [string]$BreakpointFunction = "UVexKitNodeCircleSpline::Cook"
)

$UEProcess = Get-Process -Name "UnrealEditor*" -ErrorAction SilentlyContinue | Select-Object -First 1
if (-not $UEProcess) {
    Write-Host "Error: UnrealEditor process not found"
    exit 1
}

$PID_UE = $UEProcess.Id
Write-Host "Found UnrealEditor PID: $PID_UE"

$PluginRoot = (Resolve-Path (Join-Path $PSScriptRoot "..\..\..")).Path

# 符号路径
$SymPath = "$PluginRoot\Binaries\Win64;srv*"

# 创建 cdb 命令脚本
$CdbScript = @"
.sympath $SymPath
.reload /f UnrealEditor-VexKit.dll
x UnrealEditor_VexKit!*$BreakpointFunction*
bp UnrealEditor_VexKit!$BreakpointFunction
bl
.echo Breakpoint set. Waiting for trigger...
g
"@

$ScriptFile = "$PluginRoot\Agent\Tools\cdb_commands.txt"
$CdbScript | Out-File -FilePath $ScriptFile -Encoding ASCII

Write-Host "CDB script created at: $ScriptFile"
Write-Host "To attach and debug, run:"
Write-Host "  cdb -p $PID_UE -cf `"$ScriptFile`""
