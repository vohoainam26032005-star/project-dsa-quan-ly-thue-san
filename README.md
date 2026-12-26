# Project DSA – Quản lý thuê sân thể thao

Môn Cấu trúc dữ liệu & Giải thuật (C++). Trọng tâm: **tự định nghĩa kiểu dữ liệu và dùng đúng mục đích**.
Kịch bản lệnh soạn bằng Excel, lưu thành `.csv`. Chương trình đọc lệnh, thực thi trên CTDL rồi dùng `graphics.h` vẽ chính các CTDL.

## Cấu trúc thư mục

| Thư mục / file | Ai sửa | Nội dung |
|---|---|---|
| `include/` | cả nhóm, **Nam quyết định** | File `.h` dùng chung. Đã chốt thì không tự sửa |
| `ds/` | Dương (phiên A, nhánh `phien-a`) | ADT template tự viết: `DynamicArray`, `DList`, `Stack`, `Queue`, `BST`, `AVL`, `HashTable`, `MinHeap` |
| `core/` | Vũ (phiên B, nhánh `phien-b`) | Đọc CSV, bộ chạy lệnh, sắp xếp, tham lam, quy hoạch động |
| `gui/`, `main.cpp` | Nam (phiên C, nhánh `phien-c`) | Vẽ bằng graphics.h, ghép chương trình |
| `data/` | Vũ | `san.csv`, `khach.csv`, `lenh.csv` (demo), `lenh_test.csv` (kiểm thử), `lenh_lon.csv` (10.000 lệnh), `kich_ban.xlsx` (soạn lệnh bằng Excel) |
| `tests/` | cả nhóm | Unit test và kiểm thử tích hợp |
| `benchmark/` | Nam | Đo hiệu năng, số liệu và biểu đồ Excel |
| `docs/` | cả nhóm | Báo cáo, `Giai_thich_code.docx` (giải thích từng đoạn code), slide `.pptx` (lời nói nằm trong phần ghi chú) và bản `.pdf`, kịch bản demo, đề xuất bước 0 |
| `thu_vien/winbgim/` | – | Thư viện graphics.h (WinBGIm) đã build sẵn cho MinGW 32-bit |

## Biên dịch và chạy

Yêu cầu: MinGW **32-bit** (`C:\MinGW\bin\g++.exe`, đã thử với GCC 6.3.0).
Không cần chép gì vào `C:\MinGW`: thư viện nằm sẵn trong `thu_vien/winbgim/`.

```
build.bat              bấm đúp hoặc gõ trong thư mục project
app.exe                chạy data/lenh.csv
app.exe data/x.csv     chạy file lệnh khác
kiem_thu.bat           biên dịch và chạy toàn bộ kiểm thử
do_hieu_nang.bat       đo thời gian, ghi benchmark/thoi_gian.csv
```

| Phím | Tác dụng |
|---|---|
| `1` – `5` | Đổi màn hình: 1 lịch sân, 2 cây AVL/BST, 3 bảng băm, 4 Queue/Stack, 5 DSLK đôi và giải thuật |
| `B` | Màn hình 2: đổi giữa cây AVL và BST |
| `Space` | Chạy lệnh tiếp theo trong `lenh.csv` rồi vẽ lại |
| `←` `→` | Xem ngày trước / sau |
| `R` | Chạy lại từ đầu |
| `P` | Chụp màn hình ra `anh_chup/` |
| `Esc` | Thoát |

Chụp ảnh tự động (dùng cho báo cáo): `app.exe --chup 8` chạy 8 lệnh rồi lưu các màn hình ra `anh_chup/`.

**Lưu ý:** g++ 6.3 không đọc được đường dẫn có dấu tiếng Việt, nên `build.bat` chỉ dùng đường dẫn tương đối.
Nếu tự gõ lệnh g++ thì phải `cd` vào thư mục project trước.

## Định dạng `lenh.csv`

```
Lenh,San,Ngay,BatDau,KetThuc,SDT,K
DAT,S01,05/12,07:00,08:30,0901234567,
HUY,S01,05/12,07:00,,,
UNDO,,,,,,
TIM,,,,,0901234567,
TIM_TRONG,,05/12,18:00,19:00,,
TOPK,,,,,,3
THONG_KE,,,,,,
GOI_Y_LUOT,S01,07/12,,,,
GOI_Y_TIEN,S01,07/12,,,,
```

`GOI_Y_LUOT` chọn được nhiều lượt nhất (tham lam), `GOI_Y_TIEN` chọn được nhiều tiền nhất (quy hoạch động), trên các phiếu đã đặt và đang chờ của một sân trong một ngày. `THONG_KE` ghi thêm `bao_cao.csv`.

Lưu từ Excel dạng **CSV UTF-8**, không dấu. Ngày là `dd/mm`, giờ là `hh:mm`, khung giờ là khoảng nửa mở `[BatDau, KetThuc)`.

## Git

- Nhánh: `main` (bản đã ghép), `phien-a` (Dương), `phien-b` (Vũ), `phien-c` (Nam).
- Mỗi người chỉ sửa thư mục của mình, làm trên nhánh của mình, rồi gộp vào `main`.
- Không commit `app.exe`, `*.o`, `anh_chup/`, `bao_cao.csv` (đã có trong `.gitignore`).

## Thư viện WinBGIm

Mã nguồn gốc của Michael Main (University of Colorado), tải từ `home.cs.colorado.edu/~main/bgi/source/`, build lại bằng MinGW 6.3.
Đã sửa 1 lỗi trong `src/text.cxx`: phép chia số nguyên trong `set_font` làm `setusercharsize()` không đổi được cỡ chữ.
Build lại: biên dịch các file trong `thu_vien/winbgim/src` (`misc.cxx` cần `-std=gnu++98`), rồi `ar rcs libbgi.a *.o`.
