@echo off
REM AI-assisted: Build script to compile the Snake game for HTML5 (Web) via Emscripten.
REM Purpose: Produce web/index.html using Raylib's minshell.html, ASYNCIFY, and increased stack size.

setlocal
set "EMSDK_ENV=D:\emsdk\emsdk_env.bat"
set "RAYLIB_SRC=D:\raylib\src"

where emcc >nul 2>nul
if errorlevel 1 (
    if exist "%EMSDK_ENV%" (
        call "%EMSDK_ENV%"
    ) else (
        echo Error: emsdk_env.bat not found at %EMSDK_ENV%
        exit /b 1
    )
)

if not exist web mkdir web

emcc src/main.c src/game.c src/render.c src/snake.c src/map.c src/booster.c src/audio.c ^
    -o web/index.html ^
    -Os -Wall -DPLATFORM_WEB ^
    -I"%RAYLIB_SRC%" ^
    "%RAYLIB_SRC%\libraylib.a" ^
    -sUSE_GLFW=3 ^
    -sASYNCIFY ^
    -sSTACK_SIZE=1048576 ^
    -sINITIAL_MEMORY=67108864 ^
    --preload-file assets ^
    --shell-file shell.html

if errorlevel 1 (
    echo Web build failed.
    exit /b 1
)

echo Build complete: web\index.html
endlocal