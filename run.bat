@echo off
cls
echo ========================================
echo   RestaurantHub - Restaurant Management
echo ========================================
echo.

if not exist RestaurantHub.exe (
    echo ERROR: RestaurantHub.exe not found!
    echo Please run build.bat first.
    echo.
    pause
    exit /b 1
)

if not exist data mkdir data

echo Starting RestaurantHub...
echo.
echo Login Credentials:
echo   Admin:   admin / admin123
echo   Waiter:  waiter / waiter123
echo   Chef:    chef / chef123
echo   Cashier: cashier / cashier123
echo.
echo ========================================
echo.

RestaurantHub.exe

echo.
echo ========================================
echo   Thank you for using RestaurantHub!
echo ========================================
pause

