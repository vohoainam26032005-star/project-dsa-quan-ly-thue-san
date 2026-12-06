# Project DSA – Quản lý thuê sân thể thao

Môn Cấu trúc dữ liệu & Giải thuật (C++). Trọng tâm: **tự định nghĩa kiểu dữ liệu và dùng đúng mục đích**.
Kịch bản lệnh soạn bằng Excel, lưu thành `.csv`. Chương trình đọc lệnh, thực thi trên CTDL rồi dùng `graphics.h` vẽ chính các CTDL.

## Cấu trúc thư mục

| Thư mục / file | Ai sửa | Nội dung |
|---|---|---|
| `include/` | cả nhóm, **Nam quyết định** | File `.h` dùng chung. Đã chốt thì không tự sửa |
| `ds/` | Dương (phiên A, nhánh `phien-a`) | 7 ADT template tự viết + unit test |
| `core/` | Vũ (phiên B, nhánh `phien-b`) | Đọc CSV, bộ chạy lệnh, giải thuật |
| `gui/`, `main.cpp` | Nam (phiên C, nhánh `phien-c`) | Vẽ bằng graphics.h, ghép chương trình |
| `data/` | Vũ | `san.csv`, `lenh.csv`, sau này `lenh_test.csv`, `lenh_lon.csv` |
| `docs/` | cả nhóm | Biên bản họp, báo cáo, slide |
| `thu_vien/winbgim/` | – | Thư viện graphics.h (WinBGIm) đã build sẵn cho MinGW 32-bit |

## Biên dịch và chạy

Yêu cầu: MinGW **32-bit** (`C:\MinGW\bin\g++.exe`, đã thử với GCC 6.3.0).
Không cần chép gì vào `C:\MinGW`: thư viện nằm sẵn trong `thu_vien/winbgim/`.

```
build.bat          (bấm đúp hoặc gõ trong thư mục project)
app.exe
```

`build.bat` tự chọn bộ chạy lệnh: dùng `core/bo_chay_lenh.cpp` của Vũ nếu đã có, còn chưa có thì dùng bản giả lập `gui/bo_chay_lenh_tam.cpp`.

| Phím | Tác dụng |
|---|---|
| `1` – `4` | Đổi màn hình: 1 lịch sân, 2 cây BST/AVL, 3 bảng băm, 4 Queue/Stack |
| `Space` | Chạy lệnh tiếp theo trong `lenh.csv` rồi vẽ lại |
| `←` `→` | Xem ngày trước / sau |
| `R` | Chạy lại từ đầu |
| `P` | Chụp màn hình ra `anh_chup/` |
| `Esc` | Thoát |

Chụp ảnh tự động (dùng cho báo cáo): `app.exe --chup 8` chạy 8 lệnh rồi lưu 4 màn hình ra `anh_chup/`.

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
```

Lưu từ Excel dạng **CSV UTF-8**, không dấu. Ngày là `dd/mm`, giờ là `hh:mm`, khung giờ là khoảng nửa mở `[BatDau, KetThuc)`.

## Git

- Nhánh: `main` (bản đã ghép), `phien-a` (Dương), `phien-b` (Vũ), `phien-c` (Nam).
- Mỗi người chỉ sửa thư mục của mình, làm trên nhánh của mình, rồi gộp vào `main`.
- Không commit `app.exe`, `*.o`, `anh_chup/` (đã có trong `.gitignore`).

## Thư viện WinBGIm

Mã nguồn gốc của Michael Main (University of Colorado), tải từ `home.cs.colorado.edu/~main/bgi/source/`, build lại bằng MinGW 6.3.
Đã sửa 1 lỗi trong `src/text.cxx`: phép chia số nguyên trong `set_font` làm `setusercharsize()` không đổi được cỡ chữ.
Build lại: biên dịch các file trong `thu_vien/winbgim/src` (`misc.cxx` cần `-std=gnu++98`), rồi `ar rcs libbgi.a *.o`.
