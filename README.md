# Quản lý thuê sân cầu lông VND

Đồ án cuối kỳ môn Giải thuật và Cấu trúc dữ liệu (Algorithms and Data Structures, ALDS335764).
Đề tài: **Thiết kế cấu trúc dữ liệu, thuật toán và xây dựng chương trình quản lý thuê sân thể thao**.
Trọng tâm là chọn đúng cấu trúc dữ liệu cho từng thao tác; các cấu trúc được cài đặt riêng trong `ds/`, không dùng lớp chứa của STL.
Kịch bản lệnh soạn bằng Excel, lưu thành `.csv`. Chương trình đọc từng lệnh, thực thi trên các cấu trúc dữ liệu đó, rồi dùng `graphics.h` vẽ sân và chính các cấu trúc này.

![Màn hình 1](docs/man_hinh_1.png)

Cơ sở có 8 sân, mở cửa 05:00 – 23:00. Giá một giờ (`data/bang_gia.csv`):

| Khung giờ | Khách thường | Học sinh, sinh viên |
|---|---|---|
| 05:00 – 16:00 | 80.000đ | 60.000đ |
| 16:00 – 23:00 | 120.000đ | 100.000đ |

Phiếu nằm vắt qua 16:00 được cắt làm hai phần, mỗi phần tính theo giá của khung giờ đó.

## Sơ đồ giải pháp

Mỗi khối có ba dòng: nhiệm vụ, cấu trúc dữ liệu, thuật toán. Các sơ đồ khác nằm trong `docs/so_do/`, mở bằng draw.io để sửa được.

![Sơ đồ khối](docs/so_do/2_so_do_khoi_vi.drawio.png)

## Cấu trúc thư mục

| Thư mục / file | Phụ trách | Nội dung |
|---|---|---|
| `include/` | cả nhóm | Các kiểu dùng chung: `San`, `Khach`, `KhungGia`, `PhieuDat`, `Lenh`, `TrangThaiVe` |
| `ds/` | Dương | Các kiểu dữ liệu (template): `DynamicArray`, `DList`, `Stack`, `Queue`, `BST`, `AVL`, `HashTable`, `MinHeap` |
| `core/` | Vũ | Đọc CSV, bảng giá, bộ chạy lệnh, sắp xếp, tham lam, quy hoạch động |
| `gui/`, `main.cpp` | Nam | Vẽ bằng graphics.h, ghép chương trình |
| `data/` | Vũ | `san.csv`, `khach.csv`, `bang_gia.csv`, `lenh.csv` (demo), `lenh_test.csv` (kiểm thử), `lenh_lon.csv` (10.000 lệnh), `kich_ban.xlsx` (soạn dữ liệu bằng Excel) |
| `tests/` | cả nhóm | Unit test và kiểm thử tích hợp |
| `benchmark/` | Nam | Đo hiệu năng, số liệu và biểu đồ Excel |
| `docs/` | cả nhóm | Xem bảng dưới |
| `thu_vien/winbgim/` | – | Thư viện graphics.h (WinBGIm) đã build sẵn cho MinGW 32-bit |

| File trong `docs/` | Nội dung |
|---|---|
| `Bao_cao_Quan_ly_thue_san.docx` | Báo cáo tiếng Việt |
| `Report_Court_Rental_Management_EN.docx` | Báo cáo tiếng Anh, cùng nội dung |
| `Slide_Quan_ly_thue_san.pptx`, `.pdf` | Slide; lời nói nằm trong phần ghi chú, bấm vào khối ở slide 4 để mở code |
| `Kich_ban_thuyet_trinh.docx` | Phần nói của Vũ, Nam, Dương theo từng slide, đoạn code ở file nào dòng nào, câu hỏi hay gặp, lời dẫn demo |
| `Giai_thich_code.docx` | Giải thích từng đoạn code |
| `kich_ban_demo.md` | Tóm tắt các bước demo |
| `so_do/` | Sơ đồ khối và lưu đồ, bản Việt và Anh: file gốc `.drawio` (9 trang) và ảnh `.drawio.png` |

## Biên dịch và chạy

Cần Windows và MinGW **32-bit** (`C:\MinGW\bin\g++.exe`, đã thử với GCC 6.3.0).
Không cần chép gì vào `C:\MinGW`: thư viện đồ họa nằm sẵn trong `thu_vien/winbgim/`.

```
build.bat              bấm đúp hoặc gõ trong thư mục project
app.exe                chạy data/lenh.csv
app.exe data/x.csv     chạy file lệnh khác
kiem_thu.bat           biên dịch và chạy toàn bộ kiểm thử
do_hieu_nang.bat       đo thời gian (khoảng 1 phút), ghi benchmark/thoi_gian.csv
```

| Phím | Tác dụng |
|---|---|
| `Space` | Chạy lệnh tiếp theo trong `lenh.csv` rồi vẽ lại |
| `1` – `5` | Đổi màn hình: 1 sân và lịch, 2 cây AVL/BST, 3 bảng băm, 4 Queue và Stack, 5 danh sách liên kết đôi và giải thuật |
| `←` `→` | Màn hình 1: xem ngày trước, ngày sau |
| `↑` `↓` | Màn hình 1: lùi, tiến 30 phút |
| `B` | Màn hình 2: đổi giữa cây AVL và BST |
| `R` | Chạy lại từ đầu |
| `P` | Chụp màn hình ra `anh_chup/` |
| `Esc` | Thoát |

Bấm chuột vào các tab và các nút ở thanh dưới cũng được.
Chụp ảnh tự động: `app.exe --chup 8` chạy 8 lệnh rồi lưu các màn hình ra `anh_chup/`.

**Lưu ý:** g++ 6.3 không đọc được đường dẫn có dấu tiếng Việt, nên `build.bat` chỉ dùng đường dẫn tương đối.
Nếu tự gõ lệnh g++ thì phải `cd` vào thư mục project trước.

## Định dạng dữ liệu

`san.csv`

```
MaSan,TenSan
S01,Sân VND 1
```

`khach.csv`, cột `HSSV` ghi `1` là học sinh, sinh viên. Khách chưa có trong file được thêm khi đặt sân lần đầu và tính giá thường.

```
SDT,TenKhach,HSSV
0901234567,Nguyễn Văn An,1
```

`bang_gia.csv`, các khung giờ phải nối tiếp nhau. Đầu khung thứ nhất là giờ mở cửa, cuối khung cuối cùng là giờ đóng cửa.

```
Tu,Den,GiaThuong,GiaHSSV
05:00,16:00,80000,60000
16:00,23:00,120000,100000
```

`lenh.csv`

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

Lưu từ Excel dạng **CSV UTF-8**. Ngày là `dd/mm`, giờ là `hh:mm`, khung giờ là khoảng nửa mở `[BatDau, KetThuc)`.

## Git

Cả nhóm làm chung trên một nhánh `main`:

```
git clone https://github.com/vohoainam26032005-star/project-dsa-quan-ly-thue-san.git
git pull               trước khi bắt đầu sửa
git add -A
git commit -m "noi dung da sua"
git push
```

Hai người không sửa cùng một file một lúc. `app.exe`, `*.o`, `anh_chup/`, `bao_cao.csv` không đưa lên (đã có trong `.gitignore`).

## Thư viện WinBGIm

Mã nguồn gốc của Michael Main (University of Colorado), tải từ `home.cs.colorado.edu/~main/bgi/source/`, build lại bằng MinGW 6.3.
Phần vẽ chữ trong `src/text.cxx` đã sửa, các chỗ sửa ghi `[sua]`:

- Hai font dùng trong chương trình là Times New Roman thường (`TRIPLEX_FONT`) và đậm (`BOLD_FONT`).
- Chuỗi UTF-8 được đổi sang Unicode trước khi vẽ nên hiện được tiếng Việt có dấu. Chữ vẽ trên nền trong suốt.
- `setusercharsize()` đổi được cỡ chữ (bản gốc chia số nguyên nên bị mất tỉ lệ).
- Font được giữ lại dùng tiếp. Bản gốc tạo font mới mỗi lần vẽ mà không giải phóng, chạy lâu sẽ hết tài nguyên đồ họa.

Vì vậy phải dùng bản nằm trong thư mục này, không dùng `libbgi.a` tải ở nơi khác.
Build lại: biên dịch các file trong `thu_vien/winbgim/src` (`misc.cxx` cần `-std=gnu++98`), rồi `ar rcs libbgi.a *.o`.
