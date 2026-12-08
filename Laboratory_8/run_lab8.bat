@echo off
REM ===================================================================
REM  Laboratory 8 - Automated Build, Validation & Benchmark Suite
REM  Cloud Infrastructure DSL: Yacc/Bison vs GenAI-Translated C Parser
REM ===================================================================
setlocal enabledelayedexpansion

cd /d "%~dp0"

set "LAB6_TOOLS=..\Laboratory_6\tools"
set "BISON=bison"
set "FLEX=flex"
if exist "%LAB6_TOOLS%\win_bison.exe" (
    set "BISON=%LAB6_TOOLS%\win_bison.exe"
    set "FLEX=%LAB6_TOOLS%\win_flex.exe"
)

set "PY=python"
if exist "%LOCALAPPDATA%\Python\bin\python.exe" (
    set "PY=%LOCALAPPDATA%\Python\bin\python.exe"
)

if not exist "bin" mkdir "bin"
if not exist "output" mkdir "output"

echo ===================================================================
echo  STEP 1: Generate Reference Yacc/Bison Parser (LALR(1))
echo ===================================================================
pushd src\yacc
"%~dp0%LAB6_TOOLS%\win_bison.exe" -d -v parser.y 2>nul
if %ERRORLEVEL% NEQ 0 (
    %BISON% -d -v parser.y
    if %ERRORLEVEL% NEQ 0 (
        echo [FAIL] Bison failed to compile src\yacc\parser.y
        popd
        exit /b 1
    )
)
popd
echo [OK] Generated src\yacc\parser.tab.c and src\yacc\parser.tab.h

echo.
echo ===================================================================
echo  STEP 2: Generate Shared Flex Scanner
echo ===================================================================
pushd src\common
"%~dp0%LAB6_TOOLS%\win_flex.exe" -o lex.yy.c scanner.lxi 2>nul
if %ERRORLEVEL% NEQ 0 (
    %FLEX% -o lex.yy.c scanner.lxi
    if %ERRORLEVEL% NEQ 0 (
        echo [FAIL] Flex failed to compile src\common\scanner.lxi
        popd
        exit /b 1
    )
)
popd
echo [OK] Generated src\common\lex.yy.c

echo.
echo ===================================================================
echo  STEP 3: Compile Yacc/Bison and GenAI C Parsers with GCC (-O2)
echo ===================================================================
gcc -O2 -Wall -Wno-unused-function -Isrc\common -Isrc\yacc -o bin\yacc_parser.exe src\yacc\parser.tab.c src\common\lex.yy.c src\common\st.c
if %ERRORLEVEL% NEQ 0 (
    echo [FAIL] GCC failed to compile bin\yacc_parser.exe
    exit /b 1
)
echo [OK] Built bin\yacc_parser.exe

gcc -O2 -Wall -Wextra -Wno-unused-function -DUSE_GENAI_PARSER -Isrc\common -Isrc\genai -o bin\genai_parser.exe src\genai\genai_parser.c src\common\lex.yy.c src\common\st.c
if %ERRORLEVEL% NEQ 0 (
    echo [FAIL] GCC failed to compile bin\genai_parser.exe
    exit /b 1
)
echo [OK] Built bin\genai_parser.exe

echo.
echo ===================================================================
echo  STEP 4: Run Validation, LOC, Compile-Time ^& Large-DSL Benchmarks
echo ===================================================================
if "%~1"=="" (
    "%PY%" tools\benchmark_compare.py --all --runs 5
) else (
    "%PY%" tools\benchmark_compare.py %*
)
if %ERRORLEVEL% NEQ 0 (
    echo [FAIL] Validation or benchmark step reported an error.
    exit /b 1
)

echo.
echo ===================================================================
echo  Laboratory 8 verification and benchmarks completed successfully!
echo ===================================================================
exit /b 0
