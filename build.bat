@echo off
rem build.bat - Bien dich chuong trinh ra app.exe (MinGW g++ 32-bit + WinBGIm trong thu_vien\)
rem Chay file nay ngay trong thu muc project (bam dup hoac go build.bat).
rem Luu y: g++ 6.3 khong doc duoc duong dan co dau tieng Viet, nen o day chi dung duong dan tuong doi.
cd /d "%~dp0"
set PATH=C:\MinGW\bin;%PATH%

rem Bo chay lenh: dung ban that cua Vu (core\) neu da co, neu chua thi dung ban gia lap trong gui\
if exist core\bo_chay_lenh.cpp (
    set CORE=core\*.cpp
    echo [build] Dung bo chay lenh that: core\
) else (
    set CORE=gui\bo_chay_lenh_tam.cpp
    echo [build] Chua co core\bo_chay_lenh.cpp - dung ban gia lap gui\bo_chay_lenh_tam.cpp
)

set GUI=gui\khung.cpp gui\man_hinh_lich.cpp gui\man_hinh_queue_stack.cpp
set DS=
if exist ds\*.cpp set DS=ds\*.cpp

g++ -std=c++11 -O2 -Wall -Wno-write-strings main.cpp %GUI% %CORE% %DS% -o app.exe ^
    -Ithu_vien\winbgim\include -Lthu_vien\winbgim\lib ^
    -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
if errorlevel 1 (
    echo [build] LOI bien dich
    exit /b 1
)
echo [build] Xong: app.exe
