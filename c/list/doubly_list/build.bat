@echo off

set "file=doubly_list.c main.c"
set "target=doubly_list.exe"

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