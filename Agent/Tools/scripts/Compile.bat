@echo off
setlocal

if "%UE_ENGINE_ROOT%"=="" (
    echo Error: Please set the UE_ENGINE_ROOT environment variable to your Unreal Engine root directory.
    exit /b 1
)

if "%UE_PROJECT_FILE%"=="" (
    for %%F in ("%~dp0..\..\..\..\..\*.uproject") do set "UE_PROJECT_FILE=%%~fF"
)

if "%UE_PROJECT_FILE%"=="" (
    echo Error: Could not find a .uproject file. Set UE_PROJECT_FILE to your .uproject path.
    exit /b 1
)

for %%F in ("%UE_PROJECT_FILE%") do set "PROJECT_NAME=%%~nF"

"%UE_ENGINE_ROOT%\Engine\Build\BatchFiles\Build.bat" -Target="%PROJECT_NAME%Editor Win64 Development -Project=\"%UE_PROJECT_FILE%\"" -Target="ShaderCompileWorker Win64 Development -Project=\"%UE_PROJECT_FILE%\" -Quiet" -WaitMutex -FromMsBuild -architecture=x64
