@echo off
rem kiem_thu.bat - Bien dich va chay tat ca unit test va kiem thu tich hop.
cd /d "%~dp0"
set PATH=C:\MinGW\bin;%PATH%
set CO=-std=c++11 -O1 -Wall -Wextra
set LOI=0
g++ %CO% tests\test_ds.cpp -o tests\test_ds.exe || set LOI=1
g++ %CO% tests\test_core.cpp core\csv.cpp -o tests\test_core.exe || set LOI=1
g++ %CO% tests\kiem_thu_tich_hop.cpp core\bo_chay_lenh.cpp core\csv.cpp -o tests\kiem_thu_tich_hop.exe || set LOI=1
if %LOI%==1 ( echo LOI bien dich & exit /b 1 )
tests\test_ds.exe || set LOI=1
tests\test_core.exe || set LOI=1
tests\kiem_thu_tich_hop.exe || set LOI=1
if %LOI%==0 ( echo ===== TAT CA DAT ===== ) else ( echo ===== CO KIEM THU HONG ===== )
exit /b %LOI%
