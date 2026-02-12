@echo off

cmake --build build --config Debug --target GameOfLife
if %errorlevel% neq 0 exit /b %errorlevel%
"build\Debug\GameOfLife.exe"