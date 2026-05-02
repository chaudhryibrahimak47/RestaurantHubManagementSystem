@echo off
echo ========================================
echo   RestaurantHub Build Script
echo ========================================
echo.

echo Compiling RestaurantHub...
g++ -std=c++14 -I. -IDataStructures -IModels -IManagers -ICLI -o RestaurantHub main.cpp

if %errorlevel% == 0 (
    echo.
    echo ========================================
    echo   BUILD SUCCESSFUL!
    echo ========================================
    echo.
    echo Executable created: RestaurantHub.exe
    echo.
    echo To run the application:
    echo   RestaurantHub.exe
    echo.
    echo Login credentials are in CREDENTIALS.txt
    echo.
) else (
    echo.
    echo ========================================
    echo   BUILD FAILED!
    echo ========================================
    echo.
    echo Please check for errors above.
)

pause

