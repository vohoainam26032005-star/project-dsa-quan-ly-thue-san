# Họp Bước 0 – Bản đề xuất để chốt

*Nam soạn ngày 06/12/2026.*

> Cập nhật 28/12/2026: phần mềm đã hoàn thành. Các mục dưới đã sửa theo bản cuối: 8 sân cầu lông VND, giá theo khung giờ và học sinh sinh viên, cả nhóm làm chung nhánh `main`. Chi tiết xem `README.md`.

## 1. Kiểu nghiệp vụ (`include/kieu_nghiep_vu.h`)

| Kiểu | Trường chính | Ghi chú |
|---|---|---|
| `San` | `ma`, `ten` | Khóa của BST/AVL là `ma` |
| `KhungGia` | `tu`, `den`, `giaThuong`, `giaHSSV` | Giá một giờ trong một khung giờ |
| `Khach` | `sdt`, `ten`, `hssv`, `soLuot` | Khóa của bảng băm là `sdt`; `soLuot` dùng cho TOPK (heap) |
| `PhieuDat` | `id`, `maSan`, `ngay`, `batDau`, `ketThuc`, `sdt`, `tien` | Khóa sắp xếp lịch là `(ngay, batDau)` |
| `Lenh` | `loai`, `maSan`, `ngay`, `batDau`, `ketThuc`, `sdt`, `k` | Một dòng của `lenh.csv` |
| `KetQuaLenh` | `ma`, `thongBao`, `idPhieu` | Bộ chạy lệnh trả về, GUI hiển thị |

Quy ước: ngày lưu dạng số `MMDD` (05/12 → 1205), giờ lưu bằng số phút (07:30 → 450), khoảng nửa mở `[s, e)`.

## 2. Giao diện giữa ba phần

```
 data/*.csv ──► core/ (Vũ)  BoChayLenh ──► dùng ADT trong ds/ (Dương)
                       │
                       └─ layTrangThaiVe() ──► TrangThaiVe ──► gui/ (Nam) vẽ
```

- `include/bo_chay_lenh.h`: lớp `BoChayLenh` với `napSan`, `napGia`, `napKhach`, `napLenh`, `conLenh`, `chayLenhTiepTheo`, `datLai`, `layTrangThaiVe`.
- `include/du_lieu_ve.h`: struct `TrangThaiVe`, gồm danh sách sân, phiếu, hàng chờ, stack hoàn tác, cây, bảng băm, kết quả giải thuật và lệnh vừa chạy. Dùng mảng cố định, không dùng lớp chứa của STL.

## 3. Định dạng CSV

- `san.csv`: `MaSan,TenSan`
- `khach.csv`: `SDT,TenKhach,HSSV`
- `bang_gia.csv`: `Tu,Den,GiaThuong,GiaHSSV`
- `lenh.csv`: `Lenh,San,Ngay,BatDau,KetThuc,SDT,K`, với lệnh là DAT, HUY, UNDO, TIM, TIM_TRONG, TOPK, THONG_KE, GOI_Y_LUOT, GOI_Y_TIEN
- Lưu dạng CSV UTF-8, dòng đầu là tiêu đề.
