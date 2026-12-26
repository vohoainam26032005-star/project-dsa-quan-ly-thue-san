# Họp Bước 0 – Bản đề xuất để chốt

*Nam soạn ngày 06/12/2026. Họp xong thì sửa file này thành biên bản.*

> Cập nhật 26/12/2026: phần mềm đã hoàn thành. Khi khác với bản đề xuất này thì theo code và `README.md`: thêm lệnh `GOI_Y_LUOT`, `GOI_Y_TIEN`, hàm `napKhach`, file `khach.csv` và màn hình 5.

## 1. Kiểu nghiệp vụ (`include/kieu_nghiep_vu.h`)

| Kiểu | Trường chính | Ghi chú |
|---|---|---|
| `San` | `ma`, `ten`, `giaGio` | Khóa của BST/AVL là `ma` |
| `Khach` | `sdt`, `ten`, `soLuot` | Khóa của bảng băm là `sdt`; `soLuot` dùng cho TOPK (heap) |
| `PhieuDat` | `id`, `maSan`, `ngay`, `batDau`, `ketThuc`, `sdt` | Khóa sắp xếp lịch là `(ngay, batDau)` |
| `Lenh` | `loai`, `maSan`, `ngay`, `batDau`, `ketThuc`, `sdt`, `k` | Một dòng của `lenh.csv` |
| `KetQuaLenh` | `ma`, `thongBao`, `idPhieu` | Bộ chạy lệnh trả về, GUI hiển thị |

Quy ước: ngày lưu dạng số `MMDD` (05/12 → 1205), giờ lưu bằng số phút (07:30 → 450), khoảng nửa mở `[s, e)`.

> Nếu Dương đã có bản `kieu_nghiep_vu.h` chốt thì dùng bản của Dương, chỉ cần giữ được các hàm/trường mà `include/du_lieu_ve.h` dùng.

## 2. Giao diện giữa 3 phiên

```
 data/lenh.csv ──► core/ (Vũ)  BoChayLenh ──► dùng ADT trong ds/ (Dương)
                          │
                          └─ layTrangThaiVe() ──► TrangThaiVe ──► gui/ (Nam) vẽ
```

- `include/bo_chay_lenh.h`: lớp `BoChayLenh` với `napSan`, `napLenh`, `conLenh`, `chayLenhTiepTheo`, `datLai`, `layTrangThaiVe`.
- `include/du_lieu_ve.h`: struct `TrangThaiVe`, gồm danh sách sân, phiếu, hàng chờ, stack hoàn tác và lệnh vừa chạy. Dùng mảng cố định, không dùng STL.
- Tuần 7 bổ sung phần cây BST/AVL và bảng băm vào `TrangThaiVe` (Dương và Nam thống nhất định dạng `veLen()`).

## 3. Định dạng CSV

- `san.csv`: `MaSan,TenSan,GiaGio`
- `lenh.csv`: `Lenh,San,Ngay,BatDau,KetThuc,SDT,K`, với lệnh là DAT, HUY, UNDO, TIM, TIM_TRONG, TOPK, THONG_KE
- Lưu dạng CSV UTF-8, không dấu, dòng đầu là tiêu đề.

## 4. Cần cả nhóm xác nhận

- [ ] Đồng ý tên trường và quy ước ngày/giờ ở mục 1
- [ ] Vũ cài `BoChayLenh` đúng chữ ký trong `include/bo_chay_lenh.h` (file `core/bo_chay_lenh.cpp`)
- [ ] Dương xác nhận tên 7 ADT và file `.h` trong `ds/`
- [ ] Mời 2 bạn vào repo GitHub, mỗi người clone về và checkout nhánh của mình
