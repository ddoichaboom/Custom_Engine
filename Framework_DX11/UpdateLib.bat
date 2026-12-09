@echo off
rem Usage : UpdateLib.bat <Module>      ( Engine | Game )
rem Copy a DLL module's headers and import library to <Module>SDK,
rem and every DLL in its Bin next to each executable project that loads it.

cd /d "%~dp0"

set "MODULE=%~1"
if "%MODULE%"=="" (
	echo UpdateLib : module name is missing.
	exit /b 1
)

if not exist "%MODULE%SDK\Inc" mkdir "%MODULE%SDK\Inc"
if not exist "%MODULE%SDK\Lib" mkdir "%MODULE%SDK\Lib"

xcopy /y /s /q "%MODULE%\Public\*.h" "%MODULE%SDK\Inc\" || exit /b 1
xcopy /y /q "%MODULE%\Bin\%MODULE%.lib" "%MODULE%SDK\Lib\" || exit /b 1

rem Executable projects. A project that does not exist yet is skipped.
rem *.dll : third-party DLLs kept in the module's Bin travel with it.
for %%A in (Launcher Editor) do (
	if exist "%%A\Default" (
		if not exist "%%A\Bin" mkdir "%%A\Bin"
		xcopy /y /q "%MODULE%\Bin\*.dll" "%%A\Bin\" || exit /b 1
	)
)
