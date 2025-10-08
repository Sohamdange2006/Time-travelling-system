@echo off
SET SRC=filesys.cpp
SET OUTPUT=program.exe

echo Compiling %SRC%...

g++ -std=c++17 -Wall -Wextra -O2 %SRC% -o %OUTPUT%
if %errorlevel% neq 0 (
    echo Compilation failed!
    exit /b %errorlevel%
)

echo Compilation successful.
echo Running %OUTPUT%...
echo --------------------------------
%OUTPUT%
echo --------------------------------
pause