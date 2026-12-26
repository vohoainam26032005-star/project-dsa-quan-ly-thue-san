@echo off
rem do_hieu_nang.bat - Bien dich va do thoi gian, ket qua ghi vao benchmark\thoi_gian.csv
rem --stack: cap 32 MB stack vi BST suy bien de quy sau toi 20000 tang.
cd /d "%~dp0"
set PATH=C:\MinGW\bin;%PATH%
g++ -std=c++11 -O2 -Wall benchmark\do_hieu_nang.cpp core\bo_chay_lenh.cpp core\csv.cpp -o benchmark\do_hieu_nang.exe -Wl,--stack,33554432
if errorlevel 1 exit /b 1
benchmark\do_hieu_nang.exe
