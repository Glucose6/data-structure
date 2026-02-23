@echo off

set "file=array.c main.c"
set "target=array.exe"

echo Building %file% to %target%...
gcc %file% -o %target%

if %errorlevel% == 0 (
    echo Build successful
    echo Starting running %target% ...
    echo -----------------------------------
    %target%
    echo -----------------------------------
    echo End running of %target%
) else (
    echo Build failed
)

pause