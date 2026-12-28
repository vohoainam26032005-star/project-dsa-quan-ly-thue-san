@echo off
rem build.bat - Bien dich chuong trinh ra app.exe (MinGW g++ 32-bit + WinBGIm trong thu_vien\)
rem Bam dup file nay, hoac go build.bat trong thu muc project.
rem Luu y: g++ 6.3 khong doc duoc duong dan co dau tieng Viet, nen o day chi dung duong dan tuong doi.
rem ds\ la template nam trong file .h nen khong can bien dich rieng.
cd /d "%~dp0"
set PATH=C:\MinGW\bin;%PATH%

set CORE=core\bo_chay_lenh.cpp core\csv.cpp
set GUI=gui\ve_co_ban.cpp gui\hinh_ve.cpp gui\khung.cpp gui\man_hinh_san.cpp gui\man_hinh_cay.cpp gui\man_hinh_bang_bam.cpp gui\man_hinh_queue_stack.cpp gui\man_hinh_giai_thuat.cpp

g++ -std=c++11 -O2 -Wall -Wno-write-strings main.cpp %GUI% %CORE% -o app.exe ^
    -Ithu_vien\winbgim\include -Lthu_vien\winbgim\lib ^
    -lbgi -lgdi32 -lcomdlg32 -luuid -loleaut32 -lole32
if errorlevel 1 (
    echo [build] LOI bien dich
    exit /b 1
)
echo [build] Xong: app.exe
