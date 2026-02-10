@echo off
:: Build only the GameOfLife target (avoid building extra test targets)
cmake --build build --config Debug --target GameOfLife
if %errorlevel% neq 0 exit /b %errorlevel%
"build\Debug\GameOfLife.exe"