@echo off
setlocal
pushd "%~dp0"
set "OBJ=%TEMP%\pocket-gravity-%RANDOM%.o"
zig cc -target wasm32-freestanding -Oz -g0 -fno-builtin -ffreestanding -nostdlib -Wall -Wextra -c game.c -o "%OBJ%"
if errorlevel 1 goto failed
zig wasm-ld --no-entry --allow-undefined --export=init --export=resize --export=frame --export=key --export=pointer --export=cancel --export=audio --export=score --strip-all "%OBJ%" -o journey.wasm
if errorlevel 1 goto failed
del "%OBJ%"
popd
exit /b 0
:failed
popd
exit /b 1
